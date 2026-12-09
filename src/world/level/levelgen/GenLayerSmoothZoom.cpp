#include "world/level/levelgen/GenLayerSmoothZoom.h"

#include <cstring>

#include "util/IntCache.h"

namespace RevisionEngine
{

GenLayerSmoothZoom::GenLayerSmoothZoom(std::int64_t l, GenLayer* genlayer) : GenLayer(l)
{
    parent = genlayer;
}

int* GenLayerSmoothZoom::getInts(int i, int j, int k, int l)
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
            ai1[i3++ + i2] = j3 + ((k3 - j3) * nextInt(256)) / 256;
            ai1[i3] = j3 + ((i4 - j3) * nextInt(256)) / 256;
            const int k4 = j3 + ((i4 - j3) * nextInt(256)) / 256;
            const int l4 = k3 + ((j4 - k3) * nextInt(256)) / 256;
            ai1[i3++ + i2] = k4 + ((l4 - k4) * nextInt(256)) / 256;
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

GenLayer* GenLayerSmoothZoom::func_35517_a(std::int64_t l, GenLayer* genlayer, int i)
{
    GenLayer* obj = genlayer;
    for (int j = 0; j < i; j++)
    {
        obj = new GenLayerSmoothZoom(l + static_cast<std::int64_t>(j), obj);
    }
    return obj;
}

} // namespace RevisionEngine
