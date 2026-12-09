#pragma once

#include "world/level/IChunkProvider.h"
#include "util/LongHashMap.h"

#include <vector>

namespace RevisionEngine
{

class Chunk;
class EmptyChunk;
class World;

// Holds the chunks that the server sends to a client.
class ChunkProviderClient : public IChunkProvider
{
public:
    explicit ChunkProviderClient(World* world);
    ~ChunkProviderClient() override;

    ChunkProviderClient(const ChunkProviderClient&) = delete;
    ChunkProviderClient& operator=(const ChunkProviderClient&) = delete;

    // IChunkProvider
    bool chunkExists(int i, int j) override;
    Chunk* provideChunk(int i, int j) override;
    Chunk* loadChunk(int i, int j) override;
    void populate(IChunkProvider* ichunkprovider, int i, int j) override;
    bool saveChunks(bool flag, IProgressUpdate* iprogressupdate) override;
    bool unload100OldestChunks() override;
    bool canSave() override;
    std::string makeString() override;
    std::vector<SpawnListEntry*>* func_40377_a(EnumCreatureType* enumcreaturetype, int i, int j, int k) override;
    ChunkPosition* func_40376_a(World* world, const std::string& s, int i, int j, int k) override;

    void func_539_c(int i, int j);

    int loadedChunkCount() const
    {
        return const_cast<LongHashMap<Chunk*>&>(chunkMapping).getNumHashElements();
    }

private:
    EmptyChunk* blankChunk;
    LongHashMap<Chunk*> chunkMapping;
    std::vector<Chunk*> field_889_c;
    World* worldObj;
};

} // namespace RevisionEngine

