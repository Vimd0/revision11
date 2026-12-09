#include "world/level/levelgen/GenLayerSwampRivers.h"

#include "world/level/biome/BiomeGenBase.h"
#include "util/IntCache.h"

namespace RevisionEngine
{

GenLayerSwampRivers::GenLayerSwampRivers(std::int64_t l, GenLayer* genlayer) : GenLayer(l)
{
    parent = genlayer;
}

int* GenLayerSwampRivers::getInts(int i, int j, int k, int l)
{
    const int* ai = parent->getInts(i - 1, j - 1, k + 2, l + 2);
    int* ai1 = RevisionEngine::util::IntCache::getIntCache(k * l);
    for (int i1 = 0; i1 < l; i1++)
    {
        for (int j1 = 0; j1 < k; j1++)
        {
            initChunkSeed(j1 + i, i1 + j);
            const int k1 = ai[j1 + 1 + (i1 + 1) * (k + 2)];
            if (k1 == BiomeGenBase::swampland->biomeID && nextInt(6) == 0)
            {
                ai1[j1 + i1 * k] = BiomeGenBase::river->biomeID;
            }
            else
            {
                ai1[j1 + i1 * k] = k1;
            }
        }
    }
    return ai1;
}

} // namespace RevisionEngine
