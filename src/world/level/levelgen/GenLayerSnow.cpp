#include "world/level/levelgen/GenLayerSnow.h"

#include "world/level/biome/BiomeGenBase.h"
#include "util/IntCache.h"

namespace RevisionEngine
{

GenLayerSnow::GenLayerSnow(std::int64_t l, GenLayer* genlayer) : GenLayer(l)
{
    parent = genlayer;
}

int* GenLayerSnow::getInts(int i, int j, int k, int l)
{
    const int i1 = i - 1;
    const int j1 = j - 1;
    const int k1 = k + 2;
    const int l1 = l + 2;
    const int* ai = parent->getInts(i1, j1, k1, l1);
    int* ai1 = RevisionEngine::util::IntCache::getIntCache(k * l);
    for (int i2 = 0; i2 < l; i2++)
    {
        for (int j2 = 0; j2 < k; j2++)
        {
            const int k2 = ai[j2 + 1 + (i2 + 1) * k1];
            initChunkSeed(j2 + i, i2 + j);
            if (k2 == 0)
            {
                ai1[j2 + i2 * k] = 0;
                continue;
            }
            int l2 = nextInt(5);
            if (l2 == 0)
            {
                l2 = BiomeGenBase::icePlains->biomeID;
            }
            else
            {
                l2 = 1;
            }
            ai1[j2 + i2 * k] = l2;
        }
    }
    return ai1;
}

} // namespace RevisionEngine
