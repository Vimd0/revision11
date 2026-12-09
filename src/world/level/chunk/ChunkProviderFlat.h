#pragma once

#include "world/level/IChunkProvider.h"
#include "util/Random.h"

#include <cstdint>
#include <string>
#include <vector>

namespace RevisionEngine
{

class Chunk;
class ChunkPosition;
class EnumCreatureType;
class IProgressUpdate;
class MapGenVillage;
class SpawnListEntry;
class World;

// Generates superflat terrain.
class ChunkProviderFlat : public IChunkProvider
{
public:
    ChunkProviderFlat(World* world, std::int64_t l, bool flag);
    ~ChunkProviderFlat() override;

    Chunk* loadChunk(int i, int j) override;
    Chunk* provideChunk(int i, int j) override;
    bool chunkExists(int i, int j) override;
    void populate(IChunkProvider* ichunkprovider, int i, int j) override;
    bool saveChunks(bool flag, IProgressUpdate* iprogressupdate) override;
    bool unload100OldestChunks() override;
    bool canSave() override;
    std::string makeString() override;
    std::vector<SpawnListEntry*>* func_40377_a(EnumCreatureType* enumcreaturetype, int i, int j, int k) override;
    ChunkPosition* func_40376_a(World* world, const std::string& s, int i, int j, int k) override;

private:
    void func_46051_a(std::uint8_t* abyte0);

    World* field_46055_a;
    RevisionEngine::util::Random* field_46053_b;
    const bool field_46054_c;
    MapGenVillage* field_46052_d;
};

} // namespace RevisionEngine
