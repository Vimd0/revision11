#pragma once

#include "world/level/IChunkProvider.h"
#include "util/LongHashMap.h"

#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

namespace RevisionEngine
{

class Chunk;
class ChunkPosition;
class EntityPlayer;
class EnumCreatureType;
class IChunkLoader;
class SpawnListEntry;
class World;

// Caches loaded chunks and loads or generates new ones.
class ChunkProvider : public IChunkProvider
{
public:
    ChunkProvider(World* world, IChunkLoader* ichunkloader, IChunkProvider* ichunkprovider);
    ~ChunkProvider() override;

    bool chunkExists(int i, int j) override;
    void dropChunk(int i, int j);
    Chunk* loadChunk(int i, int j) override;
    Chunk* provideChunk(int i, int j) override;
    void populate(IChunkProvider* ichunkprovider, int i, int j) override;
    bool saveChunks(bool flag, IProgressUpdate* iprogressupdate) override;
    bool unload100OldestChunks() override;
    bool canSave() override;
    std::string makeString() override;
    std::vector<SpawnListEntry*>* func_40377_a(EnumCreatureType* enumcreaturetype, int i, int j, int k) override;
    ChunkPosition* func_40376_a(World* world, const std::string& s, int i, int j, int k) override;

private:
    Chunk* loadChunkFromFile(int i, int j);
    void unloadAndSaveChunkData(Chunk* chunk);
    void unloadAndSaveChunk(Chunk* chunk);

    std::unordered_set<std::int64_t> droppedChunksSet;
    Chunk* emptyChunk;
    IChunkProvider* chunkProvider;
    IChunkLoader* chunkLoader;
    LongHashMap<Chunk*> chunkMap;
    std::vector<Chunk*> chunkList;
    World* worldObj;
    int field_35392_h;
};

} // namespace RevisionEngine
