#pragma once

#include "world/level/biome/BiomeCacheBlock.h"
#include "util/LongHashMap.h"

#include <cstdint>
#include <vector>

namespace RevisionEngine
{

// Chunk-sized cache of generated biomes.
class BiomeCache
{
public:
    explicit BiomeCache(WorldChunkManager* worldchunkmanager);
    ~BiomeCache();

    BiomeCacheBlock* getBiomeCacheBlock(int i, int j);
    BiomeGenBase* getBiomeGenAt(int i, int j);
    float getTemperature(int i, int j);
    float getRainfall(int i, int j);
    void cleanupCache();
    BiomeGenBase** getCachedBiomes(int i, int j);
    static WorldChunkManager* getWorldChunkManager(BiomeCache* biomecache);
    void setBiomeIds(int i, int j, const std::uint8_t* ids, int count);

private:
    WorldChunkManager* const chunkmanager;
    std::int64_t lastCleanupTime;
    LongHashMap<BiomeCacheBlock*> cacheMap;
    std::vector<BiomeCacheBlock*> cache;
};

} // namespace RevisionEngine
