#include "world/level/WorldChunkManager.h"

#include "world/level/biome/BiomeCache.h"
#include "world/level/biome/BiomeGenBase.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/level/levelgen/GenLayer.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"
#include "util/IntCache.h"
#include "util/Random.h"

#include <algorithm>
#include <cstring>

namespace RevisionEngine
{

using RevisionEngine::util::IntCache;

namespace
{

template <typename T, typename SizeMap>
T* ensureBufferSize(T* buffer, std::size_t needed, SizeMap& sizeMap)
{
    if (buffer != nullptr)
    {
        typename SizeMap::iterator it = sizeMap.find(buffer);
        if (it != sizeMap.end())
        {
            if (it->second >= needed)
            {
                return buffer;
            }
            sizeMap.erase(it);
            delete[] buffer;
            buffer = new T[needed];
            sizeMap[buffer] = needed;
            return buffer;
        }
        // Buffer owned by the caller (e.g. a fixed-size vector). Assume it was
        // sized correctly, matching Java's `length >= k * l` reuse path.
        return buffer;
    }
    buffer = new T[needed];
    sizeMap[buffer] = needed;
    return buffer;
}

} // namespace

WorldChunkManager::WorldChunkManager() : rendererBiomeGenCache(nullptr), temperatureCache(nullptr), biomeCache(nullptr), field_34903_b(nullptr), biomeIndexLayer(nullptr), temperatureLayer(nullptr), rainfallLayer(nullptr)
{
    biomeCache = new BiomeCache(this);
    biomesToSpawnIn.push_back(BiomeGenBase::forest);
    biomesToSpawnIn.push_back(BiomeGenBase::plains);
    biomesToSpawnIn.push_back(BiomeGenBase::taiga);
    biomesToSpawnIn.push_back(BiomeGenBase::field_46047_u);
    biomesToSpawnIn.push_back(BiomeGenBase::field_46048_t);
}

WorldChunkManager::~WorldChunkManager()
{
    delete biomeCache;
    biomeCache = nullptr;
}

WorldChunkManager::WorldChunkManager(World* world) : WorldChunkManager()
{
    std::array<GenLayer*, 5> agenlayer = GenLayer::func_35497_a(world->getWorldSeed(), world->getWorldInfo()->func_46133_t());
    field_34903_b = agenlayer[0];
    biomeIndexLayer = agenlayer[1];
    temperatureLayer = agenlayer[2];
    rainfallLayer = agenlayer[3];
}

std::vector<BiomeGenBase*>& WorldChunkManager::getBiomesToSpawnIn()
{
    return biomesToSpawnIn;
}

BiomeGenBase* WorldChunkManager::getBiomeGenAtChunkCoord(ChunkCoordIntPair* chunkcoordintpair)
{
    return getBiomeGenAt(chunkcoordintpair->chunkXPos << 4, chunkcoordintpair->chunkZPos << 4);
}

BiomeGenBase* WorldChunkManager::getBiomeGenAt(int i, int j)
{
    return biomeCache->getBiomeGenAt(i, j);
}

float WorldChunkManager::getRainfall(int i, int j)
{
    return biomeCache->getRainfall(i, j);
}

float* WorldChunkManager::getRainfall(float* af, int i, int j, int k, int l)
{
    IntCache::resetIntCache();
    af = ensureBufferSize(af, static_cast<std::size_t>(k * l), floatBufferSizeMap);
    int* ai = rainfallLayer->getInts(i, j, k, l);
    for (int i1 = 0; i1 < k * l; i1++)
    {
        float f = static_cast<float>(ai[i1]) / 65536.0f;
        if (f > 1.0f)
        {
            f = 1.0f;
        }
        af[i1] = f;
    }
    return af;
}

float WorldChunkManager::getTemperature(int i, int j, int k)
{
    return getTemperatureAtHeight(biomeCache->getTemperature(i, k), j);
}

float WorldChunkManager::getTemperatureAtHeight(float f, int i)
{
    (void)i;
    return f;
}

float* WorldChunkManager::initTemperatureCache(int i, int j, int k, int l)
{
    temperatureCache = getTemperatures(temperatureCache, i, j, k, l);
    return temperatureCache;
}

float* WorldChunkManager::getTemperatures(float* af, int i, int j, int k, int l)
{
    IntCache::resetIntCache();
    af = ensureBufferSize(af, static_cast<std::size_t>(k * l), floatBufferSizeMap);
    int* ai = temperatureLayer->getInts(i, j, k, l);
    for (int i1 = 0; i1 < k * l; i1++)
    {
        float f = static_cast<float>(ai[i1]) / 65536.0f;
        if (f > 1.0f)
        {
            f = 1.0f;
        }
        af[i1] = f;
    }
    return af;
}

BiomeGenBase** WorldChunkManager::func_35557_b(BiomeGenBase** abiomegenbase, int i, int j, int k, int l)
{
    IntCache::resetIntCache();
    abiomegenbase = ensureBufferSize(abiomegenbase, static_cast<std::size_t>(k * l), biomeBufferSizeMap);
    int* ai = field_34903_b->getInts(i, j, k, l);
    for (int i1 = 0; i1 < k * l; i1++)
    {
        abiomegenbase[i1] = BiomeGenBase::biomeList[ai[i1]];
    }
    return abiomegenbase;
}

BiomeGenBase** WorldChunkManager::loadRendererData(int i, int j, int k, int l)
{
    if (k == 16 && l == 16 && (i & 0xf) == 0 && (j & 0xf) == 0)
    {
        return biomeCache->getCachedBiomes(i, j);
    }
    else
    {
        rendererBiomeGenCache = loadBlockGeneratorData(rendererBiomeGenCache, i, j, k, l);
        return rendererBiomeGenCache;
    }
}

BiomeGenBase** WorldChunkManager::loadBlockGeneratorData(BiomeGenBase** abiomegenbase, int i, int j, int k, int l)
{
    return getBiomeGenAt(abiomegenbase, i, j, k, l, true);
}

BiomeGenBase** WorldChunkManager::getBiomeGenAt(BiomeGenBase** abiomegenbase, int i, int j, int k, int l, bool flag)
{
    IntCache::resetIntCache();
    abiomegenbase = ensureBufferSize(abiomegenbase, static_cast<std::size_t>(k * l), biomeBufferSizeMap);
    if (flag && k == 16 && l == 16 && (i & 0xf) == 0 && (j & 0xf) == 0)
    {
        BiomeGenBase** abiomegenbase1 = biomeCache->getCachedBiomes(i, j);
        std::memcpy(abiomegenbase, abiomegenbase1, sizeof(BiomeGenBase*) * k * l);
        return abiomegenbase;
    }
    int* ai = biomeIndexLayer->getInts(i, j, k, l);
    for (int i1 = 0; i1 < k * l; i1++)
    {
        abiomegenbase[i1] = BiomeGenBase::biomeList[ai[i1]];
    }
    return abiomegenbase;
}

bool WorldChunkManager::areBiomesViable(int i, int j, int k, std::vector<BiomeGenBase*>& list)
{
    int l = (i - k) >> 2;
    int i1 = (j - k) >> 2;
    int j1 = (i + k) >> 2;
    int k1 = (j + k) >> 2;
    int l1 = (j1 - l) + 1;
    int i2 = (k1 - i1) + 1;
    int* ai = field_34903_b->getInts(l, i1, l1, i2);
    for (int j2 = 0; j2 < l1 * i2; j2++)
    {
        BiomeGenBase* biomegenbase = BiomeGenBase::biomeList[ai[j2]];
        if (std::find(list.begin(), list.end(), biomegenbase) == list.end())
        {
            return false;
        }
    }
    return true;
}

ChunkPosition* WorldChunkManager::func_35556_a(int i, int j, int k, std::vector<BiomeGenBase*>& list, RevisionEngine::util::Random& random)
{
    int l = (i - k) >> 2;
    int i1 = (j - k) >> 2;
    int j1 = (i + k) >> 2;
    int k1 = (j + k) >> 2;
    int l1 = (j1 - l) + 1;
    int i2 = (k1 - i1) + 1;
    int* ai = field_34903_b->getInts(l, i1, l1, i2);
    ChunkPosition* chunkposition = nullptr;
    int j2 = 0;
    for (int k2 = 0; k2 < l1 * i2; k2++)
    {
        int l2 = (l + k2 % l1) << 2;
        int i3 = (i1 + k2 / l1) << 2;
        BiomeGenBase* biomegenbase = BiomeGenBase::biomeList[ai[k2]];
        if (std::find(list.begin(), list.end(), biomegenbase) != list.end() && (chunkposition == nullptr || random.nextInt(j2 + 1) == 0))
        {
            chunkposition = new ChunkPosition(l2, 0, i3);
            j2++;
        }
    }
    return chunkposition;
}

void WorldChunkManager::cleanupCache()
{
    biomeCache->cleanupCache();
}

void WorldChunkManager::setBiomeIds(int i, int j, const std::uint8_t* ids, int count)
{
    biomeCache->setBiomeIds(i, j, ids, count);
}

void WorldChunkManager::getBiomeIds(int baseX, int baseZ, std::vector<std::uint8_t>& out)
{
    out.assign(256, 0);
    for (int x = 0; x < 16; ++x)
    {
        for (int z = 0; z < 16; ++z)
        {
            BiomeGenBase* biome = getBiomeGenAt(baseX + x, baseZ + z);
            out[x * 16 + z] = biome != nullptr ? static_cast<std::uint8_t>(biome->biomeID) : 0;
        }
    }
}

} // namespace RevisionEngine
