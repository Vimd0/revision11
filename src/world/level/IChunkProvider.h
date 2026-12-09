#pragma once

#include <string>
#include <vector>

namespace RevisionEngine
{

class Chunk;
class ChunkPosition;
class EnumCreatureType;
class IProgressUpdate;
class SpawnListEntry;
class World;

// Provides, populates and saves the chunks of a world.
class IChunkProvider
{
public:
    virtual ~IChunkProvider() = default;

    virtual bool chunkExists(int i, int j) = 0;
    virtual Chunk* provideChunk(int i, int j) = 0;
    virtual Chunk* loadChunk(int i, int j) = 0;
    virtual void populate(IChunkProvider* ichunkprovider, int i, int j) = 0;
    virtual bool saveChunks(bool flag, IProgressUpdate* iprogressupdate) = 0;
    virtual bool unload100OldestChunks() = 0;
    virtual bool canSave() = 0;
    virtual std::string makeString() = 0;
    virtual std::vector<SpawnListEntry*>* func_40377_a(EnumCreatureType* enumcreaturetype, int i, int j, int k) = 0;
    virtual ChunkPosition* func_40376_a(World* world, const std::string& s, int i, int j, int k) = 0;
};

} // namespace RevisionEngine
