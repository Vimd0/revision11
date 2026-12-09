#include "world/level/levelgen/GenLayerZoomFuzzy.h"

#include <cstring>

#include "util/IntCache.h"

namespace RevisionEngine
{

GenLayerZoomFuzzy::GenLayerZoomFuzzy(std::int64_t l, GenLayer* genlayer) : GenLayer(l)
{
    parent = genlayer;
}

int* GenLayerZoomFuzzy::getInts(int i, int j, int k, int l)
{
    const int i1 = i >> 1;
    const int j1 = j >> 1;
    const int k1 = (k >> 1) + 3;
    const int l1 = (l >> 1) + 3;
    const int* ai = parent->getInts(i1, j1, k1, l1);
    int* ai1 = RevisionEngine::util::IntCache::getIntCache(k1 * 2 * (l1 * 2));
    const int i2 = k1 << 1;
    for (int j2 = 0; j2 < l1 - 1; j2++)
    {
        const int k2 = j2 << 1;
        int i3 = k2 * i2;
        int j3 = ai[0 + (j2 + 0) * k1];
        int k3 = ai[0 + (j2 + 1) * k1];
        for (int l3 = 0; l3 < k1 - 1; l3++)
        {
            initChunkSeed((l3 + i1) << 1, (j2 + j1) << 1);
            const int i4 = ai[l3 + 1 + (j2 + 0) * k1];
            const int j4 = ai[l3 + 1 + (j2 + 1) * k1];
            ai1[i3] = j3;
            ai1[i3++ + i2] = choose(j3, k3);
            ai1[i3] = choose(j3, i4);
            ai1[i3++ + i2] = choose(j3, i4, k3, j4);
            j3 = i4;
            k3 = j4;
        }
    }

    int* ai2 = RevisionEngine::util::IntCache::getIntCache(k * l);
    for (int l2 = 0; l2 < l; l2++)
    {
        std::memcpy(ai2 + l2 * k, ai1 + (l2 + (j & 1)) * (k1 << 1) + (i & 1), sizeof(int) * static_cast<std::size_t>(k));
    }
    return ai2;
}

int GenLayerZoomFuzzy::choose(int i, int j)
{
    return nextInt(2) != 0 ? j : i;
}

int GenLayerZoomFuzzy::choose(int i, int j, int k, int l)
{
    const int i1 = nextInt(4);
    if (i1 == 0)
    {
        return i;
    }
    if (i1 == 1)
    {
        return j;
    }
    if (i1 == 2)
    {
        return k;
    }
    return l;
}

} // namespace RevisionEngine
