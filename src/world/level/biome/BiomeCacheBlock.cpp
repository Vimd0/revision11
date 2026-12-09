#include "world/level/biome/BiomeCacheBlock.h"

#include "world/level/biome/BiomeCache.h"
#include "world/level/biome/BiomeGenBase.h"
#include "world/level/WorldChunkManager.h"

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

void BiomeCacheBlock::setBiomeIds(const std::uint8_t* ids, int count)
{
    if (ids == nullptr)
    {
        return;
    }
    const int n = count < 256 ? count : 256;
    for (int index = 0; index < n; ++index)
    {
        const int id = static_cast<int>(ids[index]) & 0xff;
        BiomeGenBase* biome = BiomeGenBase::biomeList[id];
        if (biome != nullptr)
        {
            biomes[index] = biome;
            temperatureValues[index] = biome->temperature;
            rainfallValues[index] = biome->rainfall;
        }
    }
}

} // namespace RevisionEngine
