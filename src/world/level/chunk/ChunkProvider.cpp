#include "world/level/chunk/ChunkProvider.h"
#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/ChunkCoordinates.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/level/chunk/EmptyChunk.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/EnumCreatureType.h"
#include "world/level/IChunkLoader.h"
#include "world/entity/SpawnListEntry.h"
#include "world/level/World.h"
#include "util/MathHelper.h"

#include <algorithm>
#include <cstdint>
#include <exception>
#include <unordered_set>

namespace RevisionEngine
{
namespace
{
bool columnHoldsPlayer(World* world, int chunkX, int chunkZ)
{
    if (world == nullptr)
    {
        return false;
    }
    for (EntityPlayer* player : world->playerEntities)
    {
        if (player == nullptr || player->isDead)
        {
            continue;
        }
        if ((util::MathHelper::floor_double(player->posX) >> 4) == chunkX &&
            (util::MathHelper::floor_double(player->posZ) >> 4) == chunkZ)
        {
            return true;
        }
    }
    return false;
}
} // namespace

ChunkProvider::ChunkProvider(World* world, IChunkLoader* ichunkloader, IChunkProvider* ichunkprovider) : emptyChunk(new EmptyChunk(world, new std::uint8_t[256 * world->worldHeight], 0, 0)), chunkProvider(ichunkprovider), chunkLoader(ichunkloader), worldObj(world), field_35392_h(0)
{
}

ChunkProvider::~ChunkProvider()
{
    // The provider owns every chunk it loaded from disk or generated.
    // Without this, the system would exhaust memory and freeze.
    std::unordered_set<Chunk*> seen;
    seen.reserve(chunkList.size() + 1);
    for (Chunk* chunk : chunkList)
    {
        if (chunk == nullptr || chunk == emptyChunk)
        {
            continue;
        }
        if (!seen.insert(chunk).second)
        {
            continue;
        }
        delete chunk;
    }
    delete emptyChunk;
    emptyChunk = nullptr;
    delete chunkProvider;
    chunkProvider = nullptr;
    delete chunkLoader;
    chunkLoader = nullptr;
}

bool ChunkProvider::chunkExists(int i, int j)
{
    return chunkMap.containsKey(ChunkCoordIntPair::chunkXZ2Int(i, j));
}

void ChunkProvider::dropChunk(int i, int j)
{
    if (columnHoldsPlayer(worldObj, i, j))
    {
        return;
    }
    ChunkCoordinates chunkcoordinates = worldObj->getSpawnPoint();
    int k = (i * 16 + 8) - chunkcoordinates.posX;
    int l = (j * 16 + 8) - chunkcoordinates.posZ;
    int c = 128;
    if (k < -c || k > c || l < -c || l > c)
    {
        droppedChunksSet.insert(ChunkCoordIntPair::chunkXZ2Int(i, j));
    }
}

Chunk* ChunkProvider::loadChunk(int i, int j)
{
    std::int64_t l = ChunkCoordIntPair::chunkXZ2Int(i, j);
    droppedChunksSet.erase(l);
    Chunk* chunk = chunkMap.getValueByKey(l);
    if (chunk == nullptr)
    {
        int k = 0x1c9c3c;
        if (i < -k || j < -k || i >= k || j >= k)
        {
            return emptyChunk;
        }
        // A finite map never trusts chunks on disk outside its border: old
        // saves (or a previously unbounded build) can contain ordinary terrain
        // there, which would otherwise reappear behind the edge. Regenerate the
        // stand-in chunk from the provider instead.
        if (worldObj->isWithinWorldChunkBounds(i, j))
        {
            chunk = loadChunkFromFile(i, j);
        }
        if (chunk == nullptr)
        {
            if (chunkProvider == nullptr)
            {
                chunk = emptyChunk;
            }
            else
            {
                chunk = chunkProvider->provideChunk(i, j);
            }
        }
        chunkMap.add(l, chunk);
        chunkList.push_back(chunk);
        if (chunk != nullptr)
        {
            chunk->func_4143_d();
            chunk->onChunkLoad();
        }
        chunk->populateChunk(this, this, i, j);
    }
    return chunk;
}

Chunk* ChunkProvider::provideChunk(int i, int j)
{
    Chunk* chunk = chunkMap.getValueByKey(ChunkCoordIntPair::chunkXZ2Int(i, j));
    if (chunk == nullptr)
    {
        return loadChunk(i, j);
    }
    else
    {
        return chunk;
    }
}

Chunk* ChunkProvider::loadChunkFromFile(int i, int j)
{
    if (chunkLoader == nullptr)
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
    catch (std::exception& exception)
    {
        (void)exception;
    }
    return nullptr;
}

void ChunkProvider::unloadAndSaveChunkData(Chunk* chunk)
{
    if (chunkLoader == nullptr)
    {
        return;
    }
    try
    {
        chunkLoader->saveExtraChunkData(worldObj, chunk);
    }
    catch (std::exception& exception)
    {
        (void)exception;
    }
}

void ChunkProvider::unloadAndSaveChunk(Chunk* chunk)
{
    if (chunkLoader == nullptr || chunk == nullptr)
    {
        return;
    }
    // EmptyChunk (void/ocean outside a finite map) has no block
    // array at all, and neverSave chunks must not reach the serializer:
    // it copies chunk->blocks, which would dereference null.
    if (chunk->neverSave || chunk->blocks == nullptr)
    {
        return;
    }
    try
    {
        chunk->lastSaveTime = worldObj->getWorldTime();
        chunkLoader->saveChunk(worldObj, chunk);
    }
    catch (std::exception& exception)
    {
        (void)exception;
    }
}

void ChunkProvider::populate(IChunkProvider* ichunkprovider, int i, int j)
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

bool ChunkProvider::saveChunks(bool flag, IProgressUpdate* iprogressupdate)
{
    (void)iprogressupdate;
    int i = 0;
    for (int j = 0; j < static_cast<int>(chunkList.size()); j++)
    {
        Chunk* chunk = chunkList[j];
        if (flag && !chunk->neverSave)
        {
            unloadAndSaveChunkData(chunk);
        }
        if (!chunk->needsSaving(flag))
        {
            continue;
        }
        unloadAndSaveChunk(chunk);
        chunk->isModified = false;
        if (++i == 24 && !flag)
        {
            return false;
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

bool ChunkProvider::unload100OldestChunks()
{
    for (int i = 0; i < 100; i++)
    {
        if (!droppedChunksSet.empty())
        {
            std::int64_t long1 = *droppedChunksSet.begin();
            Chunk* chunk1 = chunkMap.getValueByKey(long1);
            if (chunk1 == nullptr)
            {
                droppedChunksSet.erase(long1);
                continue;
            }
            if (columnHoldsPlayer(worldObj, chunk1->xPosition, chunk1->zPosition))
            {
                droppedChunksSet.erase(long1);
                continue;
            }
            chunk1->onChunkUnload();
            unloadAndSaveChunk(chunk1);
            unloadAndSaveChunkData(chunk1);
            droppedChunksSet.erase(long1);
            chunkMap.remove(long1);
            chunkList.erase(std::remove(chunkList.begin(), chunkList.end(), chunk1), chunkList.end());
            // Dropping is the normal way chunks leave the map. Java lets them be
            // collected; here the only owner has to free them or every chunk a
            // player walks away from stays in memory for the rest of the session.
            if (chunk1 != nullptr && chunk1 != emptyChunk)
            {
                delete chunk1;
            }
        }
    }
    for (int j = 0; j < 10; j++)
    {
        if (field_35392_h >= static_cast<int>(chunkList.size()))
        {
            field_35392_h = 0;
            break;
        }
        Chunk* chunk = chunkList[field_35392_h++];
        const double centerX = static_cast<double>(chunk->xPosition << 4) + 8.0;
        const double centerZ = static_cast<double>(chunk->zPosition << 4) + 8.0;
        bool playerNear = false;
        for (EntityPlayer* player : worldObj->playerEntities)
        {
            if (player == nullptr || player->isDead)
            {
                continue;
            }
            const double dx = player->posX - centerX;
            const double dz = player->posZ - centerZ;
            if (dx * dx + dz * dz < 288.0 * 288.0)
            {
                playerNear = true;
                break;
            }
        }
        if (!playerNear)
        {
            dropChunk(chunk->xPosition, chunk->zPosition);
        }
    }
    if (chunkLoader != nullptr)
    {
        chunkLoader->func_814_a();
    }
    return chunkProvider->unload100OldestChunks();
}

bool ChunkProvider::canSave()
{
    return true;
}

std::string ChunkProvider::makeString()
{
    return std::string("ServerChunkCache: ") + std::to_string(chunkMap.getNumHashElements()) + " Drop: " + std::to_string(droppedChunksSet.size());
}

std::vector<SpawnListEntry*>* ChunkProvider::func_40377_a(EnumCreatureType* enumcreaturetype, int i, int j, int k)
{
    return chunkProvider->func_40377_a(enumcreaturetype, i, j, k);
}

ChunkPosition* ChunkProvider::func_40376_a(World* world, const std::string& s, int i, int j, int k)
{
    return chunkProvider->func_40376_a(world, s, i, j, k);
}

} // namespace RevisionEngine
