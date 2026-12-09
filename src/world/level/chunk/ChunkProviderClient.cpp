#include "world/level/chunk/ChunkProviderClient.h"

#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/EmptyChunk.h"
#include "world/level/chunk/NibbleArray.h"
#include "world/level/World.h"

#include <algorithm>
#include <cstring>

namespace RevisionEngine
{

ChunkProviderClient::ChunkProviderClient(World* world) : chunkMapping(LongHashMap<Chunk*>()), field_889_c(), worldObj(world)
{
    // Use the (World*, uint8_t*, int, int) ctor which takes ownership of the zeroed block array.
    std::uint8_t* emptyBlocks = new std::uint8_t[256 * world->worldHeight]();
    blankChunk = new EmptyChunk(world, emptyBlocks, 0, 0);
}

ChunkProviderClient::~ChunkProviderClient()
{
    // blankChunk is owned by this provider.
    delete blankChunk;
}

bool ChunkProviderClient::chunkExists(int, int)
{
    // tautology; always returns true.
    return true;
}

void ChunkProviderClient::func_539_c(int i, int j)
{
    Chunk* chunk = provideChunk(i, j);
    if (!chunk->isEmpty())
    {
        chunk->onChunkUnload();
    }
    chunkMapping.remove(ChunkCoordIntPair::chunkXZ2Int(i, j));
    field_889_c.erase(std::remove(field_889_c.begin(), field_889_c.end(), chunk), field_889_c.end());
}

Chunk* ChunkProviderClient::loadChunk(int i, int j)
{
    // with 0xFF, add to the map, and mark loaded.
    std::uint8_t* blocks = new std::uint8_t[256 * worldObj->worldHeight]();
    Chunk* chunk = new Chunk(worldObj, blocks, i, j);
    // Fill skylight with fully lit.
    if (chunk->skylightMap != nullptr && chunk->skylightMap->data != nullptr)
    {
        std::memset(chunk->skylightMap->data, -1, static_cast<std::size_t>(1ULL << (worldObj->heightShift + 3)));
    }
    chunkMapping.add(ChunkCoordIntPair::chunkXZ2Int(i, j), chunk);
    chunk->isChunkLoaded = true;
    return chunk;
}

Chunk* ChunkProviderClient::provideChunk(int i, int j)
{
    Chunk* chunk = chunkMapping.getValueByKey(ChunkCoordIntPair::chunkXZ2Int(i, j));
    if (chunk == nullptr)
    {
        return blankChunk;
    }
    return chunk;
}

bool ChunkProviderClient::saveChunks(bool, IProgressUpdate*)
{
    return true;
}

bool ChunkProviderClient::unload100OldestChunks()
{
    return false;
}

bool ChunkProviderClient::canSave()
{
    return false;
}

void ChunkProviderClient::populate(IChunkProvider*, int, int)
{
}

std::string ChunkProviderClient::makeString()
{
    return "MultiplayerChunkCache: " + std::to_string(chunkMapping.getNumHashElements());
}

std::vector<SpawnListEntry*>* ChunkProviderClient::func_40377_a(EnumCreatureType*, int, int, int)
{
    return nullptr;
}

ChunkPosition* ChunkProviderClient::func_40376_a(World*, const std::string&, int, int, int)
{
    return nullptr;
}

} // namespace RevisionEngine

