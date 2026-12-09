#pragma once

#include "world/level/EnumWorldSize.h"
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
class MapGenBase;
class MapGenMineshaft;
class MapGenStronghold;
class MapGenVillage;
class NoiseGeneratorOctaves;
class SpawnListEntry;
class World;

// Generates normal overworld terrain.
class ChunkProviderGenerate : public IChunkProvider
{
public:
    ChunkProviderGenerate(World* world, std::int64_t l, bool flag);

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

    NoiseGeneratorOctaves* noiseGen5;
    NoiseGeneratorOctaves* noiseGen6;
    NoiseGeneratorOctaves* mobSpawnerNoise;

private:
    void generateTerrain(int i, int j, std::uint8_t* abyte0);
    void replaceBlocksForBiome(int i, int j, std::uint8_t* abyte0, BiomeGenBase** abiomegenbase);
    double* initializeNoiseField(double* ad, int i, int j, int k, int l, int i1, int j1);
    void generateOceanChunk(std::uint8_t* abyte0);
    bool isOutsideWorld(int i, int j) const;

    EnumWorldSize worldSize;
    int m_XZSize;
    RevisionEngine::util::Random* rand;
    NoiseGeneratorOctaves* noiseGen1;
    NoiseGeneratorOctaves* noiseGen2;
    NoiseGeneratorOctaves* noiseGen3;
    NoiseGeneratorOctaves* noiseGen4;
    World* worldObj;
    const bool mapFeaturesEnabled;
    double* field_4180_q;
    double* stoneNoise;
    MapGenBase* caveGenerator;
    MapGenStronghold* strongholdGenerator;
    MapGenVillage* villageGenerator;
    MapGenMineshaft* mineshaftGenerator;
    MapGenBase* ravineGenerator;
    BiomeGenBase** biomesForGeneration;
    double* noise3;
    double* noise1;
    double* noise2;
    double* noise5;
    double* noise6;
    float* field_35388_l;
    int unusedIntArray32x32[32][32];
};

} // namespace RevisionEngine

