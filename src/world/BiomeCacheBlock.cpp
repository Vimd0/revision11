#include "world/BiomeCacheBlock.h"

#include "world/BiomeCache.h"
#include "world/BiomeGenBase.h"
#include "world/WorldChunkManager.h"

namespace RevisionEngine
{

BiomeCacheBlock::BiomeCacheBlock(BiomeCache* biomecache, int i, int j) : biomeCache(biomecache), xPosition(i), zPosition(j)
{
    WorldChunkManager* worldchunkmanager = BiomeCache::getWorldChunkManager(biomecache);
    worldchunkmanager->getTemperatures(temperatureValues.data(), i << 4, j << 4, 16, 16);
    worldchunkmanager->getRainfall(rainfallValues.data(), i << 4, j << 4, 16, 16);
    worldchunkmanager->getBiomeGenAt(biomes.data(), i << 4, j << 4, 16, 16, false);
}

BiomeGenBase* BiomeCacheBlock::getBiomeGenAt(int i, int j)
{
    return biomes[i & 0xf | (j & 0xf) << 4];
}

float BiomeCacheBlock::getTemperature(int i, int j)
{
    return temperatureValues[i & 0xf | (j & 0xf) << 4];
}

float BiomeCacheBlock::getRainfall(int i, int j)
{
    return rainfallValues[i & 0xf | (j & 0xf) << 4];
}

} // namespace RevisionEngine
