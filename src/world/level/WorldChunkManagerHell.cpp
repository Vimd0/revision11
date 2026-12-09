#include "world/level/WorldChunkManagerHell.h"

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/chunk/ChunkPosition.h"
#include "util/Random.h"

#include <algorithm>

namespace RevisionEngine
{

WorldChunkManagerHell::WorldChunkManagerHell(BiomeGenBase* biomegenbase, float f, float f1) : biomeGenerator(biomegenbase), hellTemperature(f), field_4199_g(f1)
{
}

BiomeGenBase* WorldChunkManagerHell::getBiomeGenAtChunkCoord(ChunkCoordIntPair* chunkcoordintpair)
{
    (void)chunkcoordintpair;
    return biomeGenerator;
}

BiomeGenBase* WorldChunkManagerHell::getBiomeGenAt(int i, int j)
{
    (void)i;
    (void)j;
    return biomeGenerator;
}

BiomeGenBase** WorldChunkManagerHell::loadRendererData(int i, int j, int k, int l)
{
    rendererBiomeGenCache = loadBlockGeneratorData(rendererBiomeGenCache, i, j, k, l);
    return rendererBiomeGenCache;
}

BiomeGenBase** WorldChunkManagerHell::func_35557_b(BiomeGenBase** abiomegenbase, int i, int j, int k, int l)
{
    (void)i;
    (void)j;
    if (abiomegenbase == nullptr)
    {
        abiomegenbase = new BiomeGenBase*[k * l];
    }
    for (int i1 = 0; i1 < k * l; i1++)
    {
        abiomegenbase[i1] = biomeGenerator;
    }
    return abiomegenbase;
}

float* WorldChunkManagerHell::getTemperatures(float* af, int i, int j, int k, int l)
{
    (void)i;
    (void)j;
    if (af == nullptr)
    {
        af = new float[k * l];
    }
    for (int i1 = 0; i1 < k * l; i1++)
    {
        af[i1] = hellTemperature;
    }
    return af;
}

float* WorldChunkManagerHell::initTemperatureCache(int i, int j, int k, int l)
{
    return getTemperatures(new float[k * l], i, j, k, l);
}

float* WorldChunkManagerHell::getRainfall(float* af, int i, int j, int k, int l)
{
    (void)i;
    (void)j;
    if (af == nullptr)
    {
        af = new float[k * l];
    }
    for (int i1 = 0; i1 < k * l; i1++)
    {
        af[i1] = field_4199_g;
    }
    return af;
}

float WorldChunkManagerHell::getRainfall(int i, int j)
{
    (void)i;
    (void)j;
    return field_4199_g;
}

BiomeGenBase** WorldChunkManagerHell::loadBlockGeneratorData(BiomeGenBase** abiomegenbase, int i, int j, int k, int l)
{
    (void)i;
    (void)j;
    if (abiomegenbase == nullptr)
    {
        abiomegenbase = new BiomeGenBase*[k * l];
    }
    for (int i1 = 0; i1 < k * l; i1++)
    {
        abiomegenbase[i1] = biomeGenerator;
    }
    return abiomegenbase;
}

BiomeGenBase** WorldChunkManagerHell::getBiomeGenAt(BiomeGenBase** abiomegenbase, int i, int j, int k, int l, bool flag)
{
    (void)flag;
    return loadBlockGeneratorData(abiomegenbase, i, j, k, l);
}

ChunkPosition* WorldChunkManagerHell::func_35556_a(int i, int j, int k, std::vector<BiomeGenBase*>& list, RevisionEngine::util::Random& random)
{
    if (std::find(list.begin(), list.end(), biomeGenerator) != list.end())
    {
        return new ChunkPosition((i - k) + random.nextInt(k * 2 + 1), 0, (j - k) + random.nextInt(k * 2 + 1));
    }
    else
    {
        return nullptr;
    }
}

bool WorldChunkManagerHell::areBiomesViable(int i, int j, int k, std::vector<BiomeGenBase*>& list)
{
    (void)i;
    (void)j;
    (void)k;
    return std::find(list.begin(), list.end(), biomeGenerator) != list.end();
}

} // namespace RevisionEngine
