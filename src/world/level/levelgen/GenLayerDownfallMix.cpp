#include "world/level/levelgen/GenLayerDownfallMix.h"

#include "world/level/biome/BiomeGenBase.h"
#include "util/IntCache.h"

namespace RevisionEngine
{

GenLayerDownfallMix::GenLayerDownfallMix(GenLayer* genlayer, GenLayer* genlayer1, int i) : GenLayer(0L)
{
    parent = genlayer1;
    field_35507_b = genlayer;
    field_35508_c = i;
}

int* GenLayerDownfallMix::getInts(int i, int j, int k, int l)
{
    const int* ai = parent->getInts(i, j, k, l);
    const int* ai1 = field_35507_b->getInts(i, j, k, l);
    int* ai2 = RevisionEngine::util::IntCache::getIntCache(k * l);
    for (int i1 = 0; i1 < k * l; i1++)
    {
        ai2[i1] = ai1[i1] + (BiomeGenBase::biomeList[static_cast<std::size_t>(ai[i1])]->getIntRainfall() - ai1[i1]) / (field_35508_c + 1);
    }
    return ai2;
}

} // namespace RevisionEngine
