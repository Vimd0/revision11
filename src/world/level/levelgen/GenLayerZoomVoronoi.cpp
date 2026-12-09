#include "world/level/levelgen/GenLayerZoomVoronoi.h"

#include <cstring>

#include "util/IntCache.h"

namespace RevisionEngine
{

GenLayerZoomVoronoi::GenLayerZoomVoronoi(std::int64_t l, GenLayer* genlayer) : GenLayer(l)
{
    parent = genlayer;
}

int* GenLayerZoomVoronoi::getInts(int i, int j, int k, int l)
{
    i -= 2;
    j -= 2;
    const int byte0 = 2;
    const int i1 = 1 << byte0;
    const int j1 = i >> byte0;
    const int k1 = j >> byte0;
    const int l1 = (k >> byte0) + 3;
    const int i2 = (l >> byte0) + 3;
    const int* ai = parent->getInts(j1, k1, l1, i2);
    const int j2 = l1 << byte0;
    const int k2 = i2 << byte0;
    int* ai1 = RevisionEngine::util::IntCache::getIntCache(j2 * k2);
    for (int l2 = 0; l2 < i2 - 1; l2++)
    {
        int i3 = ai[0 + (l2 + 0) * l1];
        int k3 = ai[0 + (l2 + 1) * l1];
        for (int l3 = 0; l3 < l1 - 1; l3++)
        {
            const double d = static_cast<double>(i1) * 0.90000000000000002;
            initChunkSeed((l3 + j1) << byte0, (l2 + k1) << byte0);
            const double d1 = (static_cast<double>(nextInt(1024)) / 1024.0 - 0.5) * d;
            const double d2 = (static_cast<double>(nextInt(1024)) / 1024.0 - 0.5) * d;
            initChunkSeed((l3 + j1 + 1) << byte0, (l2 + k1) << byte0);
            const double d3 = (static_cast<double>(nextInt(1024)) / 1024.0 - 0.5) * d + static_cast<double>(i1);
            const double d4 = (static_cast<double>(nextInt(1024)) / 1024.0 - 0.5) * d;
            initChunkSeed((l3 + j1) << byte0, (l2 + k1 + 1) << byte0);
            const double d5 = (static_cast<double>(nextInt(1024)) / 1024.0 - 0.5) * d;
            const double d6 = (static_cast<double>(nextInt(1024)) / 1024.0 - 0.5) * d + static_cast<double>(i1);
            initChunkSeed((l3 + j1 + 1) << byte0, (l2 + k1 + 1) << byte0);
            const double d7 = (static_cast<double>(nextInt(1024)) / 1024.0 - 0.5) * d + static_cast<double>(i1);
            const double d8 = (static_cast<double>(nextInt(1024)) / 1024.0 - 0.5) * d + static_cast<double>(i1);
            const int i4 = ai[l3 + 1 + (l2 + 0) * l1];
            const int j4 = ai[l3 + 1 + (l2 + 1) * l1];
            for (int k4 = 0; k4 < i1; k4++)
            {
                int l4 = ((l2 << byte0) + k4) * j2 + (l3 << byte0);
                for (int i5 = 0; i5 < i1; i5++)
                {
                    const double d9 = (static_cast<double>(k4) - d2) * (static_cast<double>(k4) - d2) + (static_cast<double>(i5) - d1) * (static_cast<double>(i5) - d1);
                    const double d10 = (static_cast<double>(k4) - d4) * (static_cast<double>(k4) - d4) + (static_cast<double>(i5) - d3) * (static_cast<double>(i5) - d3);
                    const double d11 = (static_cast<double>(k4) - d6) * (static_cast<double>(k4) - d6) + (static_cast<double>(i5) - d5) * (static_cast<double>(i5) - d5);
                    const double d12 = (static_cast<double>(k4) - d8) * (static_cast<double>(k4) - d8) + (static_cast<double>(i5) - d7) * (static_cast<double>(i5) - d7);
                    if (d9 < d10 && d9 < d11 && d9 < d12)
                    {
                        ai1[l4++] = i3;
                        continue;
                    }
                    if (d10 < d9 && d10 < d11 && d10 < d12)
                    {
                        ai1[l4++] = i4;
                        continue;
                    }
                    if (d11 < d9 && d11 < d10 && d11 < d12)
                    {
                        ai1[l4++] = k3;
                    }
                    else
                    {
                        ai1[l4++] = j4;
                    }
                }
            }
            i3 = i4;
            k3 = j4;
        }
    }

    int* ai2 = RevisionEngine::util::IntCache::getIntCache(k * l);
    for (int j3 = 0; j3 < l; j3++)
    {
        std::memcpy(ai2 + j3 * k, ai1 + (j3 + (j & i1 - 1)) * (l1 << byte0) + (i & i1 - 1), sizeof(int) * static_cast<std::size_t>(k));
    }
    return ai2;
}

} // namespace RevisionEngine
