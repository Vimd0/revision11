#pragma once

#include "world/level/IChunkProvider.h"

#include <cstdint>
#include <string>
#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class BiomeGenBase;
class Chunk;
class ChunkPosition;
class EnumCreatureType;
class IProgressUpdate;
class NoiseGeneratorOctaves;
class SpawnListEntry;
class World;

// Generates the terrain of the End dimension.
class ChunkProviderEnd : public IChunkProvider
{
public:
    ChunkProviderEnd(World* world, std::int64_t l);
    ~ChunkProviderEnd() override;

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

    NoiseGeneratorOctaves* field_40388_a;
    NoiseGeneratorOctaves* field_40386_b;

private:
    void func_40380_a(int i, int j, std::uint8_t* abyte0, BiomeGenBase** abiomegenbase);
    void func_40381_b(int i, int j, std::uint8_t* abyte0, BiomeGenBase** abiomegenbase);
    double* func_40379_a(double* ad, int i, int j, int k, int l, int i1, int j1);

    RevisionEngine::util::Random* endRNG;
    NoiseGeneratorOctaves* field_40393_j;
    NoiseGeneratorOctaves* field_40394_k;
    NoiseGeneratorOctaves* field_40391_l;
    World* endWorld;
    double* densities;
    BiomeGenBase** biomesForGeneration;
    double* field_40387_c;
    double* field_40384_d;
    double* field_40385_e;
    double* field_40382_f;
    double* field_40383_g;
    int field_40395_h[32][32];
};

} // namespace RevisionEngine
