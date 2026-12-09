#include "world/level/levelgen/GenLayerVillageLandscape.h"

#include "util/IntCache.h"

namespace RevisionEngine
{

GenLayerVillageLandscape::GenLayerVillageLandscape(std::int64_t l, GenLayer* genlayer) : GenLayer(l), allowedBiomes{BiomeGenBase::desert, BiomeGenBase::forest, BiomeGenBase::extremeHills, BiomeGenBase::swampland, BiomeGenBase::plains, BiomeGenBase::taiga}
{
    parent = genlayer;
}

int* GenLayerVillageLandscape::getInts(int i, int j, int k, int l)
{
    const int* ai = parent->getInts(i, j, k, l);
    int* ai1 = RevisionEngine::util::IntCache::getIntCache(k * l);
    for (int i1 = 0; i1 < l; i1++)
    {
        for (int j1 = 0; j1 < k; j1++)
        {
            initChunkSeed(j1 + i, i1 + j);
            const int k1 = ai[j1 + i1 * k];
            if (k1 == 0)
            {
                ai1[j1 + i1 * k] = 0;
                continue;
            }
            if (k1 == BiomeGenBase::mushroomIsland->biomeID)
            {
                ai1[j1 + i1 * k] = k1;
                continue;
            }
            if (k1 == 1)
            {
                ai1[j1 + i1 * k] = allowedBiomes[static_cast<std::size_t>(nextInt(static_cast<int>(allowedBiomes.size()))) ]->biomeID;
            }
            else
            {
                ai1[j1 + i1 * k] = BiomeGenBase::icePlains->biomeID;
            }
        }
    }
    return ai1;
}

} // namespace RevisionEngine
