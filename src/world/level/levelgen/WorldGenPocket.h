#pragma once

#include "world/level/biome/ClimateBiome.h"
#include "world/level/IChunkProvider.h"
#include "world/level/WorldChunkManager.h"

#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace RevisionEngine
{

class BiomeGenBase;
class Chunk;
class ChunkPosition;
class EnumCreatureType;
class IProgressUpdate;
class SpawnListEntry;
class World;

// Mersenne Twister as used by Pocket Edition. This deliberately does not inherit
// from util::Random: nextInt(n) is a plain modulo, nextInt() keeps 31 bits, and the seed is truncated to 32 bits.
class PocketRandom
{
public:
    PocketRandom();
    explicit PocketRandom(std::int64_t seed);

    void setSeed(std::int64_t seed);
    std::int64_t getSeed() const;
    bool nextBoolean();
    float nextFloat();
    double nextDouble();
    int nextInt();
    int nextInt(int n);
    int nextLong();
    int nextLong(int n);
    float nextGaussian();

private:
    void initGenrand(std::uint32_t seed);
    std::uint32_t genrandInt32();

    static constexpr int N = 624;
    static constexpr int M = 397;
    std::uint32_t mt[N];
    int mti;
    std::int64_t seedValue;
    bool haveNextNextGaussian;
    float nextNextGaussian;
};

// Perlin noise with Pocket Edition gradients.
class PocketImprovedNoise
{
public:
    explicit PocketImprovedNoise(PocketRandom& random);

    float noise(float x, float y, float z);
    float getValue(float x, float y);
    float getValue(float x, float y, float z);
    void add(float* buffer, float x, float y, float z, int xSize, int ySize, int zSize, float xScale, float yScale, float zScale, float pow);

    float scale;
    float xo;
    float yo;
    float zo;

private:
    static float lerp(float t, float a, float b);
    static float grad2(int hash, float x, float z);
    static float grad(int hash, float x, float y, float z);

    int p[512];
};

// Stacked Pocket Edition noise levels.
class PocketPerlinNoise
{
public:
    explicit PocketPerlinNoise(PocketRandom& random, int levels);
    ~PocketPerlinNoise();

    float getValue(float x, float y);
    float getValue(float x, float y, float z);
    float* getRegion(float* buffer, float x, float y, float z, int xSize, int ySize, int zSize, float xScale, float yScale, float zScale);
    float* getRegion(float* buffer, int x, int z, int xSize, int zSize, float xScale, float zScale, float unusedPow);

private:
    std::vector<std::unique_ptr<PocketImprovedNoise>> noiseLevels;
    int levels;
};

void initializePocketBiomes();

// Biome and climate source for Pocket Edition worlds.
class PocketBiomeSource
{
public:
    explicit PocketBiomeSource(std::int64_t seed);

    BiomeGenBase* getBiome(int x, int z);
    float* getTemperatureBlock(int x, int z, int width, int height);
    BiomeGenBase** getBiomeBlock(int x, int z, int width, int height);

    std::vector<float> temperatures;
    std::vector<float> downfalls;
    std::vector<float> noises;
    std::vector<BiomeGenBase*> biomeBlock;

private:
    PocketRandom temperatureRandom;
    PocketRandom downfallRandom;
    PocketRandom noiseRandom;
    std::unique_ptr<PocketPerlinNoise> temperatureMap;
    std::unique_ptr<PocketPerlinNoise> downfallMap;
    std::unique_ptr<PocketPerlinNoise> noiseMap;
};

// Biome and climate source for Pocket Edition worlds.
class WorldChunkManagerPocket : public WorldChunkManager
{
public:
    explicit WorldChunkManagerPocket(World* world);
    ~WorldChunkManagerPocket() override;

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

    PocketBiomeSource source;

private:
    // Cached biome block for one chunk.
    struct SavedBiomeBlock
    {
        std::array<BiomeGenBase*, 256> biomes{};
    };

    BiomeGenBase* loadedBiomeAt(int x, int z) const;
    World* worldObj;
    std::unordered_map<std::int64_t, SavedBiomeBlock> savedBiomeBlocks;
};

enum class PocketDimensionStyle
{
    OVERWORLD,
    NETHER,
    END
};

// Generates Pocket Edition overworld, Nether and End terrain.
class ChunkProviderPocket : public IChunkProvider
{
public:
    ChunkProviderPocket(World* world, std::int64_t seed, bool mapFeatures, PocketDimensionStyle style = PocketDimensionStyle::OVERWORLD);
    ~ChunkProviderPocket() override;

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
    void prepareHeights(int chunkX, int chunkZ, std::uint8_t* blocks, const float* temperatures);
    void buildSurfaces(int chunkX, int chunkZ, std::uint8_t* blocks, BiomeGenBase** biomes);
    void postProcess(int chunkX, int chunkZ);
    void prepareNetherHeights(int chunkX, int chunkZ, std::uint8_t* blocks);
    void buildNetherSurfaces(int chunkX, int chunkZ, std::uint8_t* blocks);
    void generateNetherCaves(int chunkX, int chunkZ, std::uint8_t* blocks);
    void populateNether(int chunkX, int chunkZ);
    void prepareEndHeights(int chunkX, int chunkZ, std::uint8_t* blocks);
    void buildEndSurfaces(std::uint8_t* blocks);
    void populateEnd(int chunkX, int chunkZ);
    float* getHeights(float* buffer, int x, int y, int z, int width, int height, int depth);
    float* getNetherHeights(float* out, int x, int y, int z, int width, int height, int depth);
    float* getEndHeights(float* out, int x, int y, int z, int width, int height, int depth);
    int topSolidBlock(int x, int z);
    Chunk* createConsoleBorderChunk(int chunkX, int chunkZ);

    World* worldObj;
    PocketDimensionStyle dimensionStyle;
    bool mapFeaturesEnabled;
    PocketRandom random;
    PocketPerlinNoise lperlinNoise1;
    PocketPerlinNoise lperlinNoise2;
    PocketPerlinNoise perlinNoise1;
    PocketPerlinNoise perlinNoise2;
    PocketPerlinNoise perlinNoise3;
    PocketPerlinNoise scaleNoise;
    PocketPerlinNoise depthNoise;
    PocketPerlinNoise forestNoise;
    std::vector<float> buffer;
    std::vector<float> pnr;
    std::vector<float> ar;
    std::vector<float> br;
    std::vector<float> sr;
    std::vector<float> dr;
    std::vector<float> sandBuffer;
    std::vector<float> gravelBuffer;
    std::vector<float> depthBuffer;
};

} // namespace RevisionEngine
