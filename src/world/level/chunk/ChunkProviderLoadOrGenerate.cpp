#include "world/level/chunk/ChunkProviderLoadOrGenerate.h"

#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/EmptyChunk.h"
#include "world/level/IChunkLoader.h"
#include "platform/AppPlatform.h"
#include "client/gui/IProgressUpdate.h"
#include "world/level/World.h"

#include <cstdio>
#include <cstring>
#include <unordered_set>

namespace RevisionEngine
{

ChunkProviderLoadOrGenerate::ChunkProviderLoadOrGenerate(World* world, IChunkLoader* loader, IChunkProvider* provider) : chunkProvider(provider), chunkLoader(loader), worldObj(world), lastQueriedChunkXPos(0), lastQueriedChunkZPos(0), lastQueriedChunk(nullptr), curChunkX(0), curChunkY(0)
{
    std::memset(chunks, 0, sizeof(chunks));
    // blankChunk is a 256-height empty chunk.
    std::uint8_t* emptyBlocks = new std::uint8_t[256 * world->worldHeight]();
    blankChunk = new EmptyChunk(world, emptyBlocks, 0, 0);
}

ChunkProviderLoadOrGenerate::~ChunkProviderLoadOrGenerate()
{
    // This cache owns the chunks it loaded/generated. Without freeing them a
    // disconnect or world switch kept a 32x32 chunk ring alive per provider.
    std::unordered_set<Chunk*> seen;
    for (int i = 0; i < 1024; i++)
    {
        Chunk* chunk = chunks[i];
        if (chunk == nullptr || chunk == blankChunk)
        {
            continue;
        }
        if (!seen.insert(chunk).second)
        {
            continue;
        }
        delete chunk;
    }
    std::memset(chunks, 0, sizeof(chunks));
    delete blankChunk;
    blankChunk = nullptr;
    delete chunkProvider;
    chunkProvider = nullptr;
    delete chunkLoader;
    chunkLoader = nullptr;
}

void ChunkProviderLoadOrGenerate::setCurrentChunkOver(int i, int j)
{
    curChunkX = i;
    curChunkY = j;
}

bool ChunkProviderLoadOrGenerate::canChunkExist(int i, int j)
{
    // center chunk.
    const int radius = 15;
    return i >= curChunkX - radius && j >= curChunkY - radius &&
           i <= curChunkX + radius && j <= curChunkY + radius;
}

bool ChunkProviderLoadOrGenerate::chunkExists(int i, int j)
{
    if (!canChunkExist(i, j))
    {
        return false;
    }
    if (i == lastQueriedChunkXPos && j == lastQueriedChunkZPos &&
        lastQueriedChunk != nullptr)
    {
        return true;
    }
    int k = i & 0x1F;
    int l = j & 0x1F;
    int i1 = k + l * 32;
    return chunks[i1] != nullptr &&
           (chunks[i1] == blankChunk || chunks[i1]->isAtLocation(i, j));
}

Chunk* ChunkProviderLoadOrGenerate::loadChunk(int i, int j)
{
    // provideChunk.
    return provideChunk(i, j);
}

Chunk* ChunkProviderLoadOrGenerate::provideChunk(int i, int j)
{
    if (i == lastQueriedChunkXPos && j == lastQueriedChunkZPos &&
        lastQueriedChunk != nullptr)
    {
        return lastQueriedChunk;
    }
    if (!worldObj->findingSpawnPoint && !canChunkExist(i, j))
    {
        return blankChunk;
    }

    int k = i & 0x1F;
    int l = j & 0x1F;
    int i1 = k + l * 32;

    if (!chunkExists(i, j))
    {
        // Unload and save the old occupant of this slot.
        if (chunks[i1] != nullptr)
        {
            Chunk* replaced = chunks[i1];
            replaced->onChunkUnload();
            saveChunk(replaced);
            saveExtraChunkData(replaced);
            // The slot is the only owner of this chunk; free it after saving so
            // a long session does not accumulate every replaced chunk.
            if (replaced != blankChunk)
            {
                if (lastQueriedChunk == replaced)
                {
                    lastQueriedChunk = nullptr;
                    lastQueriedChunkXPos = 0;
                    lastQueriedChunkZPos = 0;
                }
                delete replaced;
            }
            chunks[i1] = nullptr;
        }

        // Try loading from disk.
        Chunk* chunk = func_542_c(i, j);
        if (chunk == nullptr)
        {
            // Generate new terrain if the chunk loader returned nothing.
            if (chunkProvider == nullptr)
            {
                chunk = blankChunk;
            }
            else
            {
                chunk = chunkProvider->provideChunk(i, j);
                chunk->removeUnknownBlocks();
                REV11_LOG_DEBUG("[chunk] generated %d,%d (no usable saved data)\n", i, j);
            }
        }
        chunks[i1] = chunk;
        chunk->func_4143_d();
        if (chunks[i1] != nullptr)
        {
            chunks[i1]->onChunkLoad();
        }
        chunks[i1]->populateChunk(this, this, i, j);
    }

    lastQueriedChunkXPos = i;
    lastQueriedChunkZPos = j;
    lastQueriedChunk = chunks[i1];
    return chunks[i1];
}

Chunk* ChunkProviderLoadOrGenerate::func_542_c(int i, int j)
{
    // the IChunkLoader.
    if (chunkLoader == nullptr)
    {
        return blankChunk;
    }
    // Do not resurrect pre-existing terrain outside a finite world's border;
    // fall through to the provider, which returns the ocean/void stand-in.
    if (!worldObj->isWithinWorldChunkBounds(i, j))
    {
        return nullptr;
    }
    try
    {
        Chunk* chunk = chunkLoader->loadChunk(worldObj, i, j);
        if (chunk != nullptr)
        {
            chunk->lastSaveTime = worldObj->getWorldTime();
        }
        return chunk;
    }
    catch (...)
    {
        std::fprintf(stderr, "ChunkProviderLoadOrGenerate: error loading chunk %d,%d\n", i, j);
    }
    return blankChunk;
}

void ChunkProviderLoadOrGenerate::saveExtraChunkData(Chunk* chunk)
{
    if (chunkLoader == nullptr) return;
    try
    {
        chunkLoader->saveExtraChunkData(worldObj, chunk);
    }
    catch (...)
    {
        std::fprintf(stderr, "ChunkProviderLoadOrGenerate: error saving extra data\n");
    }
}

void ChunkProviderLoadOrGenerate::saveChunk(Chunk* chunk)
{
    if (chunkLoader == nullptr || chunk == nullptr) return;
    // EmptyChunk carries no block array; saving it would crash in the loader.
    if (chunk->neverSave || chunk->blocks == nullptr) return;
    try
    {
        chunk->lastSaveTime = worldObj->getWorldTime();
        chunkLoader->saveChunk(worldObj, chunk);
    }
    catch (...)
    {
        std::fprintf(stderr, "ChunkProviderLoadOrGenerate: error saving chunk\n");
    }
}

void ChunkProviderLoadOrGenerate::populate(IChunkProvider* ichunkprovider, int i, int j)
{
    Chunk* chunk = provideChunk(i, j);
    if (!chunk->isTerrainPopulated)
    {
        chunk->isTerrainPopulated = true;
        if (chunkProvider != nullptr)
        {
            chunkProvider->populate(ichunkprovider, i, j);
            chunk->setChunkModified();
        }
    }
}

bool ChunkProviderLoadOrGenerate::saveChunks(bool flag, IProgressUpdate* iprogressupdate)
{
    int totalToSave = 0;
    int savedCount = 0;

    if (iprogressupdate != nullptr)
    {
        for (int k = 0; k < 1024; k++)
        {
            if (chunks[k] != nullptr && chunks[k]->needsSaving(flag))
            {
                totalToSave++;
            }
        }
    }

    int saved = 0;
    for (int i1 = 0; i1 < 1024; i1++)
    {
        if (chunks[i1] == nullptr) continue;

        if (flag && !chunks[i1]->neverSave)
        {
            saveExtraChunkData(chunks[i1]);
        }
        if (!chunks[i1]->needsSaving(flag)) continue;

        saveChunk(chunks[i1]);
        chunks[i1]->isModified = false;

        if (++saved == 2 && !flag)
        {
            return false;
        }
        if (iprogressupdate != nullptr && ++savedCount % 10 == 0)
        {
            iprogressupdate->setLoadingProgress((savedCount * 100) / totalToSave);
        }
    }

    if (flag)
    {
        if (chunkLoader == nullptr)
        {
            return true;
        }
        chunkLoader->saveExtraData();
    }
    return true;
}

bool ChunkProviderLoadOrGenerate::unload100OldestChunks()
{
    if (chunkLoader != nullptr)
    {
        chunkLoader->func_814_a();
    }
    return chunkProvider->unload100OldestChunks();
}

bool ChunkProviderLoadOrGenerate::canSave()
{
    return true;
}

std::string ChunkProviderLoadOrGenerate::makeString()
{
    return "ChunkCache: " + std::to_string(1024);
}

std::vector<SpawnListEntry*>* ChunkProviderLoadOrGenerate::func_40377_a(
    EnumCreatureType* enumcreaturetype, int i, int j, int k)
{
    return chunkProvider->func_40377_a(enumcreaturetype, i, j, k);
}

ChunkPosition* ChunkProviderLoadOrGenerate::func_40376_a(
    World* world, const std::string& s, int i, int j, int k)
{
    return chunkProvider->func_40376_a(world, s, i, j, k);
}

} // namespace RevisionEngine

