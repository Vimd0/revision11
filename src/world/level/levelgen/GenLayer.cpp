#include "world/level/levelgen/GenLayer.h"

#include "world/level/levelgen/GenLayerDownfall.h"
#include "world/level/levelgen/GenLayerDownfallMix.h"
#include "world/level/levelgen/GenLayerHills.h"
#include "world/level/levelgen/GenLayerIsland.h"
#include "world/level/levelgen/GenLayerMushroomIsland.h"
#include "world/level/levelgen/GenLayerRiver.h"
#include "world/level/levelgen/GenLayerRiverInit.h"
#include "world/level/levelgen/GenLayerRiverMix.h"
#include "world/level/levelgen/GenLayerShore.h"
#include "world/level/levelgen/GenLayerSmooth.h"
#include "world/level/levelgen/GenLayerSmoothZoom.h"
#include "world/level/levelgen/GenLayerSnow.h"
#include "world/level/levelgen/GenLayerSwampRivers.h"
#include "world/level/levelgen/GenLayerTemperature.h"
#include "world/level/levelgen/GenLayerTemperatureMix.h"
#include "world/level/levelgen/GenLayerVillageLandscape.h"
#include "world/level/levelgen/GenLayerZoom.h"
#include "world/level/levelgen/GenLayerZoomFuzzy.h"
#include "world/level/levelgen/GenLayerZoomVoronoi.h"
#include "world/level/levelgen/LayerIsland.h"

namespace RevisionEngine
{

std::array<GenLayer*, 5> GenLayer::func_35497_a(std::int64_t l, EnumWorldType worldType)
{
    GenLayer* obj = new LayerIsland(1L);
    obj = new GenLayerZoomFuzzy(2000L, obj);
    obj = new GenLayerIsland(1L, obj);
    obj = new GenLayerZoom(2001L, obj);
    obj = new GenLayerIsland(2L, obj);
    obj = new GenLayerSnow(2L, obj);
    obj = new GenLayerZoom(2002L, obj);
    obj = new GenLayerIsland(3L, obj);
    obj = new GenLayerZoom(2003L, obj);
    obj = new GenLayerIsland(4L, obj);
    obj = new GenLayerMushroomIsland(5L, obj);
    // Java: byte var4 = 4; if (par2WorldType == WorldType.LARGE_BIOMES) var4 = 6;
    int byte0 = 4;
    if (worldType == EnumWorldType::LARGE_BIOMES)
    {
        byte0 = 6;
    }
    GenLayer* obj1 = obj;
    obj1 = GenLayerZoom::func_35515_a(1000L, obj1, 0);
    obj1 = new GenLayerRiverInit(100L, obj1);
    obj1 = GenLayerZoom::func_35515_a(1000L, obj1, byte0 + 2);
    obj1 = new GenLayerRiver(1L, obj1);
    obj1 = new GenLayerSmooth(1000L, obj1);
    GenLayer* obj2 = obj;
    obj2 = GenLayerZoom::func_35515_a(1000L, obj2, 0);
    obj2 = new GenLayerVillageLandscape(200L, obj2);
    obj2 = GenLayerZoom::func_35515_a(1000L, obj2, 2);
    obj2 = new GenLayerHills(1000L, obj2);
    GenLayer* obj3 = new GenLayerTemperature(obj2);
    GenLayer* obj4 = new GenLayerDownfall(obj2);
    for (int i = 0; i < byte0; i++)
    {
        obj2 = new GenLayerZoom(1000 + i, obj2);
        if (i == 0)
        {
            obj2 = new GenLayerIsland(3L, obj2);
        }
        if (i == 1)
        {
            obj2 = new GenLayerShore(1000L, obj2);
        }
        if (i == 1)
        {
            obj2 = new GenLayerSwampRivers(1000L, obj2);
        }
        obj3 = new GenLayerSmoothZoom(1000 + i, obj3);
        obj3 = new GenLayerTemperatureMix(obj3, obj2, i);
        obj4 = new GenLayerSmoothZoom(1000 + i, obj4);
        obj4 = new GenLayerDownfallMix(obj4, obj2, i);
    }

    obj2 = new GenLayerSmooth(1000L, obj2);
    obj2 = new GenLayerRiverMix(100L, obj2, obj1);
    GenLayerRiverMix* genlayerrivermix = static_cast<GenLayerRiverMix*>(obj2);
    obj3 = GenLayerSmoothZoom::func_35517_a(1000L, obj3, 2);
    obj4 = GenLayerSmoothZoom::func_35517_a(1000L, obj4, 2);
    GenLayerZoomVoronoi* genlayerzoomvoronoi = new GenLayerZoomVoronoi(10L, obj2);
    obj2->initWorldGenSeed(l);
    obj3->initWorldGenSeed(l);
    obj4->initWorldGenSeed(l);
    genlayerzoomvoronoi->initWorldGenSeed(l);
    return std::array<GenLayer*, 5>{obj2, genlayerzoomvoronoi, obj3, obj4, genlayerrivermix};
}

GenLayer::GenLayer(std::int64_t l) : worldGenSeed(0), chunkSeed(0), baseSeed(l)
{
    baseSeed *= baseSeed * 0x5851f42d4c957f2dL + 0x14057b7ef767814fL;
    baseSeed += l;
    baseSeed *= baseSeed * 0x5851f42d4c957f2dL + 0x14057b7ef767814fL;
    baseSeed += l;
    baseSeed *= baseSeed * 0x5851f42d4c957f2dL + 0x14057b7ef767814fL;
    baseSeed += l;
}

void GenLayer::initWorldGenSeed(std::int64_t l)
{
    worldGenSeed = l;
    if (parent != nullptr)
    {
        parent->initWorldGenSeed(l);
    }
    worldGenSeed = worldGenSeed * (worldGenSeed * 0x5851f42d4c957f2dL + 0x14057b7ef767814fL) + baseSeed;
    worldGenSeed = worldGenSeed * (worldGenSeed * 0x5851f42d4c957f2dL + 0x14057b7ef767814fL) + baseSeed;
    worldGenSeed = worldGenSeed * (worldGenSeed * 0x5851f42d4c957f2dL + 0x14057b7ef767814fL) + baseSeed;
}

void GenLayer::initChunkSeed(std::int64_t l, std::int64_t l1)
{
    chunkSeed = worldGenSeed;
    chunkSeed = chunkSeed * (chunkSeed * 0x5851f42d4c957f2dL + 0x14057b7ef767814fL) + l;
    chunkSeed = chunkSeed * (chunkSeed * 0x5851f42d4c957f2dL + 0x14057b7ef767814fL) + l1;
    chunkSeed = chunkSeed * (chunkSeed * 0x5851f42d4c957f2dL + 0x14057b7ef767814fL) + l;
    chunkSeed = chunkSeed * (chunkSeed * 0x5851f42d4c957f2dL + 0x14057b7ef767814fL) + l1;
}

int GenLayer::nextInt(int i)
{
    int j = static_cast<int>((chunkSeed >> 24) % static_cast<std::int64_t>(i));
    if (j < 0)
    {
        j += i;
    }
    chunkSeed = chunkSeed * (chunkSeed * 0x5851f42d4c957f2dL + 0x14057b7ef767814fL) + worldGenSeed;
    return j;
}

} // namespace RevisionEngine
