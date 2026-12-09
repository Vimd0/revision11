#pragma once

#include "world/level/IChunkProvider.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class Chunk;
class EmptyChunk;
class IChunkLoader;
class IProgressUpdate;
class World;

// Loads chunks from disk or generates them near the player, with a 32x32 ring buffer.
class ChunkProviderLoadOrGenerate : public IChunkProvider
{
public:
    ChunkProviderLoadOrGenerate(World* world, IChunkLoader* loader, IChunkProvider* provider);
    ~ChunkProviderLoadOrGenerate() override;

    ChunkProviderLoadOrGenerate(const ChunkProviderLoadOrGenerate&) = delete;
    ChunkProviderLoadOrGenerate& operator=(const ChunkProviderLoadOrGenerate&) = delete;

    // Chunks outside a 15-block ring around this are rejected.
    void setCurrentChunkOver(int i, int j);

    bool canChunkExist(int i, int j);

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

private:
    Chunk* func_542_c(int i, int j);

    void saveExtraChunkData(Chunk* chunk);
    void saveChunk(Chunk* chunk);

    EmptyChunk* blankChunk;
    IChunkProvider* chunkProvider;
    IChunkLoader* chunkLoader;
    Chunk* chunks[1024];  // 32 × 32 ring buffer
    World* worldObj;

    int lastQueriedChunkXPos;
    int lastQueriedChunkZPos;
    Chunk* lastQueriedChunk;

    int curChunkX;
    int curChunkY;
};

} // namespace RevisionEngine

