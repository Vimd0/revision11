#pragma once

#include "world/level/biome/ClimateBiome.h"
#include "world/level/IChunkProvider.h"
#include "world/level/WorldChunkManager.h"
#include "util/Random.h"

#include <array>
#include <cstdint>
#include <string>
#include <unordered_map>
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
class NoiseGeneratorOctaves;
class SpawnListEntry;
class World;
class WorldGenerator;

// NoiseGenerator2 / NoiseGeneratorOctaves2 from b1.7.3. These are not the
// Perlin generators used by the 1.1 climate or terrain code.
class BetaNoise2
{
public:
    explicit BetaNoise2(RevisionEngine::util::Random& random);

    void add(double* out, double x, double z, int width, int height, double scaleX, double scaleZ, double amplitude);

private:
    static int wrap(double d);
    static double grad(const int* table, double x, double z);

    int permutations[512];
    double originX;
    double originY;
    double originZ;
};

// Sums several Beta noise layers into one climate field.
class BetaNoiseOctaves2
{
public:
    BetaNoiseOctaves2(RevisionEngine::util::Random& random, int octaves);

    double* getTemperatures(double* out, double x, double z, int width, int height, double scaleX, double scaleZ, double amplitude);

private:
    std::vector<BetaNoise2> generators;
    int octaves;
};

void initializeBetaBiomes();

// Biome and climate source for Beta-style worlds.
class WorldChunkManagerBeta : public WorldChunkManager
{
public:
    explicit WorldChunkManagerBeta(World* world);
    ~WorldChunkManagerBeta() override;

    BiomeGenBase* getBiomeGenAt(int i, int j) override;
    float getRainfall(int i, int j) override;
    float* getRainfall(float* af, int i, int j, int k, int l) override;
    float getTemperature(int i, int j, int k) override;
    float getTemperatureAtHeight(float f, int i) override;
    float* initTemperatureCache(int i, int j, int k, int l) override;
    float* getTemperatures(float* af, int i, int j, int k, int l) override;
    BiomeGenBase** func_35557_b(BiomeGenBase** abiomegenbase, int i, int j, int k, int l) override;
    BiomeGenBase** loadRendererData(int i, int j, int k, int l) override;
    BiomeGenBase** loadBlockGeneratorData(BiomeGenBase** abiomegenbase, int i, int j, int k, int l) override;
    BiomeGenBase** getBiomeGenAt(BiomeGenBase** abiomegenbase, int i, int j, int k, int l, bool flag) override;
    bool areBiomesViable(int i, int j, int k, std::vector<BiomeGenBase*>& list) override;
    ChunkPosition* func_35556_a(int i, int j, int k, std::vector<BiomeGenBase*>& list, RevisionEngine::util::Random& random) override;
    void cleanupCache() override;
    void setBiomeIds(int i, int j, const std::uint8_t* ids, int count) override;
    void getBiomeIds(int baseX, int baseZ, std::vector<std::uint8_t>& out) override;

    // b1.7.3 grass/foliage tinting reads the climate arrays produced by
    // func_4069_a, not the raw temperature used by the sky pass.
    void getClimateAt(int x, int z, double& temperature, double& humidity);

    // These are intentionally public: Beta's ChunkProviderGenerate reads the
    // exact climate arrays produced by the preceding 16x16 climate lookup.
    double* temperature;
    double* humidity;
    double* climateNoise;

private:
    // Cached biome block for one chunk.
    struct SavedBiomeBlock
    {
        std::array<BiomeGenBase*, 256> biomes{};
    };

    BiomeGenBase* climateBiome(double temperature, double humidity) const;
    void computeClimate(int x, int z, int width, int height, bool withRainfall);
    BiomeGenBase* loadedBiomeAt(int x, int z) const;

    World* worldObj;
    RevisionEngine::util::Random temperatureRandom;
    RevisionEngine::util::Random humidityRandom;
    RevisionEngine::util::Random climateRandom;
    BetaNoiseOctaves2 temperatureNoise;
    BetaNoiseOctaves2 humidityNoise;
    BetaNoiseOctaves2 climateNoiseGenerator;
    std::vector<double> temperatureBuffer;
    std::vector<double> humidityBuffer;
    std::vector<double> climateBuffer;
    std::vector<BiomeGenBase*> biomeBuffer;
    std::vector<BiomeGenBase*> rendererBiomeBuffer;
    std::vector<float> rendererTemperatureBuffer;
    BiomeGenBase** biomesForGeneration;
    std::unordered_map<std::int64_t, SavedBiomeBlock> savedBiomeBlocks;
};

enum class BetaDimensionStyle
{
    OVERWORLD,
    END
};

// Generates Beta 1.7.3 terrain, caves and features.
class ChunkProviderBeta : public IChunkProvider
{
public:
    ChunkProviderBeta(World* world, std::int64_t seed, bool mapFeatures, BetaDimensionStyle style = BetaDimensionStyle::OVERWORLD);
    ~ChunkProviderBeta() override;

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
    void generateTerrain(int chunkX, int chunkZ, std::uint8_t* blocks, BiomeGenBase** biomes, const double* temperatures);
    void replaceBlocksForBiome(int chunkX, int chunkZ, std::uint8_t* blocks, BiomeGenBase** biomes);
    double* initializeNoiseField(double* out, int x, int y, int z, int width, int height, int depth);
    WorldGenerator* treeForBiome(BiomeGenBase* biome);
    int topSolidBlock(int x, int z);
    Chunk* createConsoleBorderChunk(int chunkX, int chunkZ);
    void generateSkyIslandTerrain(int chunkX, int chunkZ, std::uint8_t* blocks, BiomeGenBase** biomes);
    void applySkyIslandSurfaces(int chunkX, int chunkZ, std::uint8_t* blocks, BiomeGenBase** biomes);

    World* worldObj;
    BetaDimensionStyle dimensionStyle;
    RevisionEngine::util::Random* rand;
    bool mapFeaturesEnabled;
    NoiseGeneratorOctaves* noise1;
    NoiseGeneratorOctaves* noise2;
    NoiseGeneratorOctaves* noise3;
    NoiseGeneratorOctaves* noise4;
    NoiseGeneratorOctaves* noise7;
    NoiseGeneratorOctaves* noise5;
    NoiseGeneratorOctaves* noise6;
    NoiseGeneratorOctaves* treeNoise;
    MapGenBase* caveGenerator;
    double* noiseField;
    double* noiseField1;
    double* noiseField2;
    double* noiseField3;
    double* climateScaleNoise;
    double* climateDepthNoise;
    double* treeNoiseBuffer;
    double* sandNoise;
    double* gravelNoise;
    double* stoneNoise;
    float* generatedTemperatures;
    BiomeGenBase** biomesForGeneration;
};

} // namespace RevisionEngine
