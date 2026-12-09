#include "world/level/biome/BiomeCache.h"

#include "world/level/biome/BiomeCacheBlock.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/WorldChunkManager.h"

#include <chrono>
#include <unordered_set>

namespace RevisionEngine
{

namespace
{
std::int64_t currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}
} // namespace

BiomeCache::BiomeCache(WorldChunkManager* worldchunkmanager) : chunkmanager(worldchunkmanager), lastCleanupTime(0L)
{
}

BiomeCache::~BiomeCache()
{
    std::unordered_set<BiomeCacheBlock*> seen;
    for (BiomeCacheBlock* block : cache)
    {
        if (block != nullptr && seen.insert(block).second)
        {
            delete block;
        }
    }
    cache.clear();
}

BiomeCacheBlock* BiomeCache::getBiomeCacheBlock(int i, int j)
{
    i >>= 4;
    j >>= 4;
    std::int64_t l = ChunkCoordIntPair::chunkXZ2Int(i, j);
    BiomeCacheBlock* biomecacheblock = cacheMap.getValueByKey(l);
    if (biomecacheblock == nullptr)
    {
        biomecacheblock = new BiomeCacheBlock(this, i, j);
        cacheMap.add(l, biomecacheblock);
        cache.push_back(biomecacheblock);
    }
    biomecacheblock->lastAccessTime = currentTimeMillis();
    return biomecacheblock;
}

BiomeGenBase* BiomeCache::getBiomeGenAt(int i, int j)
{
    return getBiomeCacheBlock(i, j)->getBiomeGenAt(i, j);
}

float BiomeCache::getTemperature(int i, int j)
{
    return getBiomeCacheBlock(i, j)->getTemperature(i, j);
}

float BiomeCache::getRainfall(int i, int j)
{
    return getBiomeCacheBlock(i, j)->getRainfall(i, j);
}

void BiomeCache::cleanupCache()
{
    std::int64_t l = currentTimeMillis();
    std::int64_t l1 = l - lastCleanupTime;
    if (l1 > 7500L || l1 < 0L)
    {
        lastCleanupTime = l;
        for (int i = 0; i < static_cast<int>(cache.size()); i++)
        {
            BiomeCacheBlock* biomecacheblock = cache[i];
            std::int64_t l2 = l - biomecacheblock->lastAccessTime;
            if (l2 > 30000L || l2 < 0L)
            {
                cache.erase(cache.begin() + i);
                i--;
                std::int64_t l3 = ChunkCoordIntPair::chunkXZ2Int(biomecacheblock->xPosition, biomecacheblock->zPosition);
                cacheMap.remove(l3);
                delete biomecacheblock;
            }
        }
    }
}

BiomeGenBase** BiomeCache::getCachedBiomes(int i, int j)
{
    return getBiomeCacheBlock(i, j)->biomes.data();
}

WorldChunkManager* BiomeCache::getWorldChunkManager(BiomeCache* biomecache)
{
    return biomecache->chunkmanager;
}

void BiomeCache::setBiomeIds(int i, int j, const std::uint8_t* ids, int count)
{
    if (ids == nullptr)
    {
        return;
    }
    getBiomeCacheBlock(i, j)->setBiomeIds(ids, count);
}

} // namespace RevisionEngine
