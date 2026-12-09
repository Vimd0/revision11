#include "world/level/levelgen/GenLayerRiverMix.h"

#include "world/level/biome/BiomeGenBase.h"
#include "util/IntCache.h"

namespace RevisionEngine
{

GenLayerRiverMix::GenLayerRiverMix(std::int64_t l, GenLayer* genlayer, GenLayer* genlayer1) : GenLayer(l)
{
    field_35512_b = genlayer;
    field_35513_c = genlayer1;
}

void GenLayerRiverMix::initWorldGenSeed(std::int64_t l)
{
    field_35512_b->initWorldGenSeed(l);
    field_35513_c->initWorldGenSeed(l);
    GenLayer::initWorldGenSeed(l);
}

int* GenLayerRiverMix::getInts(int i, int j, int k, int l)
{
    const int* ai = field_35512_b->getInts(i, j, k, l);
    const int* ai1 = field_35513_c->getInts(i, j, k, l);
    int* ai2 = RevisionEngine::util::IntCache::getIntCache(k * l);
    for (int i1 = 0; i1 < k * l; i1++)
    {
        if (ai[i1] == BiomeGenBase::ocean->biomeID)
        {
            ai2[i1] = ai[i1];
            continue;
        }
        if (ai1[i1] >= 0)
        {
            if (ai[i1] == BiomeGenBase::icePlains->biomeID)
            {
                ai2[i1] = BiomeGenBase::frozenRiver->biomeID;
                continue;
            }
            if (ai[i1] == BiomeGenBase::mushroomIsland->biomeID || ai[i1] == BiomeGenBase::mushroomIslandShore->biomeID)
            {
                ai2[i1] = BiomeGenBase::mushroomIslandShore->biomeID;
            }
            else
            {
                ai2[i1] = ai1[i1];
            }
        }
        else
        {
            ai2[i1] = ai[i1];
        }
    }
    return ai2;
}

} // namespace RevisionEngine
