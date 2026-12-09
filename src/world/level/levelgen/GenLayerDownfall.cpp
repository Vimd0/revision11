#include "world/level/levelgen/GenLayerDownfall.h"

#include "world/level/biome/BiomeGenBase.h"
#include "util/IntCache.h"

namespace RevisionEngine
{

GenLayerDownfall::GenLayerDownfall(GenLayer* genlayer) : GenLayer(0L)
{
    parent = genlayer;
}

int* GenLayerDownfall::getInts(int i, int j, int k, int l)
{
    const int* ai = parent->getInts(i, j, k, l);
    int* ai1 = RevisionEngine::util::IntCache::getIntCache(k * l);
    for (int i1 = 0; i1 < k * l; i1++)
    {
        ai1[i1] = BiomeGenBase::biomeList[static_cast<std::size_t>(ai[i1])]->getIntRainfall();
    }
    return ai1;
}

} // namespace RevisionEngine
