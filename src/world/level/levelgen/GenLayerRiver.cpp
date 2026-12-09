#include "world/level/levelgen/GenLayerRiver.h"

#include "world/level/biome/BiomeGenBase.h"
#include "util/IntCache.h"

namespace RevisionEngine
{

GenLayerRiver::GenLayerRiver(std::int64_t l, GenLayer* genlayer) : GenLayer(l)
{
    parent = genlayer;
}

int* GenLayerRiver::getInts(int i, int j, int k, int l)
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
            const int k2 = ai[j2 + 0 + (i2 + 1) * k1];
            const int l2 = ai[j2 + 2 + (i2 + 1) * k1];
            const int i3 = ai[j2 + 1 + (i2 + 0) * k1];
            const int j3 = ai[j2 + 1 + (i2 + 2) * k1];
            const int k3 = ai[j2 + 1 + (i2 + 1) * k1];
            if (k3 == 0 || k2 == 0 || l2 == 0 || i3 == 0 || j3 == 0)
            {
                ai1[j2 + i2 * k] = BiomeGenBase::river->biomeID;
                continue;
            }
            if (k3 != k2 || k3 != i3 || k3 != l2 || k3 != j3)
            {
                ai1[j2 + i2 * k] = BiomeGenBase::river->biomeID;
            }
            else
            {
                ai1[j2 + i2 * k] = -1;
            }
        }
    }
    return ai1;
}

} // namespace RevisionEngine
