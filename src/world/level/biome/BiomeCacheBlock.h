#pragma once

#include <array>
#include <cstdint>

namespace RevisionEngine
{

class BiomeCache;
class BiomeGenBase;
class WorldChunkManager;

// One cached biome block with temperature, rainfall and height.
class BiomeCacheBlock
{
public:
    std::array<float, 256> temperatureValues;
    std::array<float, 256> rainfallValues;
    std::array<BiomeGenBase*, 256> biomes;
    int xPosition;
    int zPosition;
    std::int64_t lastAccessTime;
    BiomeCache* biomeCache;

    BiomeCacheBlock(BiomeCache* biomecache, int i, int j);

    BiomeGenBase* getBiomeGenAt(int i, int j);
    float getTemperature(int i, int j);
    float getRainfall(int i, int j);
    void setBiomeIds(const std::uint8_t* ids, int count);
};

} // namespace RevisionEngine
