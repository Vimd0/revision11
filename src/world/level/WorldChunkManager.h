#pragma once

#include <cstddef>
#include <unordered_map>
#include <vector>
#include <cstdint>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class BiomeCache;
class BiomeGenBase;
class ChunkCoordIntPair;
class ChunkPosition;
class GenLayer;
class World;

// Supplies biome, temperature and rainfall data for a world.
class WorldChunkManager
{
public:
    BiomeGenBase** rendererBiomeGenCache;
    float* temperatureCache;

    WorldChunkManager(World* world);
    virtual ~WorldChunkManager();

    std::vector<BiomeGenBase*>& getBiomesToSpawnIn();
    virtual BiomeGenBase* getBiomeGenAtChunkCoord(ChunkCoordIntPair* chunkcoordintpair);
    virtual BiomeGenBase* getBiomeGenAt(int i, int j);
    virtual float getRainfall(int i, int j);
    virtual float* getRainfall(float* af, int i, int j, int k, int l);
    virtual float getTemperature(int i, int j, int k);
    virtual float getTemperatureAtHeight(float f, int i);
    virtual float* initTemperatureCache(int i, int j, int k, int l);
    virtual float* getTemperatures(float* af, int i, int j, int k, int l);
    virtual BiomeGenBase** func_35557_b(BiomeGenBase** abiomegenbase, int i, int j, int k, int l);
    virtual BiomeGenBase** loadRendererData(int i, int j, int k, int l);
    virtual BiomeGenBase** loadBlockGeneratorData(BiomeGenBase** abiomegenbase, int i, int j, int k, int l);
    virtual BiomeGenBase** getBiomeGenAt(BiomeGenBase** abiomegenbase, int i, int j, int k, int l, bool flag);
    virtual bool areBiomesViable(int i, int j, int k, std::vector<BiomeGenBase*>& list);
    virtual ChunkPosition* func_35556_a(int i, int j, int k, std::vector<BiomeGenBase*>& list, RevisionEngine::util::Random& random);
    virtual void cleanupCache();
    virtual void setBiomeIds(int i, int j, const std::uint8_t* ids, int count);
    virtual void getBiomeIds(int baseX, int baseZ, std::vector<std::uint8_t>& out);

protected:
    WorldChunkManager();

private:
    GenLayer* field_34903_b;
    GenLayer* biomeIndexLayer;
    GenLayer* temperatureLayer;
    GenLayer* rainfallLayer;
    BiomeCache* biomeCache;
    std::vector<BiomeGenBase*> biomesToSpawnIn;
    std::unordered_map<BiomeGenBase**, std::size_t> biomeBufferSizeMap;
    std::unordered_map<float*, std::size_t> floatBufferSizeMap;
};

} // namespace RevisionEngine
