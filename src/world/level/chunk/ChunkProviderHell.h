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

class Chunk;
class ChunkPosition;
class EnumCreatureType;
class IProgressUpdate;
class MapGenBase;
class MapGenNetherBridge;
class NoiseGeneratorOctaves;
class SpawnListEntry;
class World;

// hell terrain from the octave noise stack, replaces surface layers with
// gravel/slow sand/bedrock, and carves nether caves and fortresses.
class ChunkProviderHell : public IChunkProvider
{
public:
    ChunkProviderHell(World* world, std::int64_t l);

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

    NoiseGeneratorOctaves* field_4177_a;
    NoiseGeneratorOctaves* field_4176_b;
    MapGenNetherBridge* genNetherBridge;

private:
    void generateNetherTerrain(int i, int j, std::uint8_t* abyte0);
    void func_4058_b(int i, int j, std::uint8_t* abyte0);
    void generateFlatNether(int i, int j, std::uint8_t* abyte0);
    void decorateFlatNether(int i, int j);
    bool isBedrockWall(int chunkX, int chunkZ, int localX, int localZ);
    double* func_4057_a(double* ad, int i, int j, int k, int l, int i1, int j1);

    int m_XZSize;
    bool flatNether;
    bool betaNether;

    RevisionEngine::util::Random* hellRNG;
    NoiseGeneratorOctaves* field_4169_i;
    NoiseGeneratorOctaves* field_4168_j;
    NoiseGeneratorOctaves* field_4167_k;
    NoiseGeneratorOctaves* field_4166_l;
    NoiseGeneratorOctaves* field_4165_m;
    World* worldObj;
    double* field_4163_o;
    double* field_4162_p;
    double* gravelNoise;
    double* field_4160_r;
    MapGenBase* netherCaveGenerator;
    double* field_4175_c;
    double* field_4174_d;
    double* field_4173_e;
    double* field_4172_f;
    double* field_4171_g;
};

} // namespace RevisionEngine

