#include "world/item/ItemMap.h"

#include <cstddef>
#include <string>

#include "world/level/block/Block.h"
#include "world/level/chunk/Chunk.h"
#include "world/entity/Entity.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/material/MapColor.h"
#include "client/Minecraft.h"
#include "client/map/MapData.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"
#include "world/level/dimension/WorldProvider.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

namespace
{

// Console maps use scale 3 (1024 blocks across the 128 pixel texture).
// Finite maps such as pocket worlds pick the smallest scale that still covers
// the whole map, so the border lands inside the item instead of far outside.
// MapItemRenderer draws every finite world at the console frame size, so the
// pocket map's finer scale fills the same 108 px area as a console map.
int mapScaleForWorld(World* world)
{
    if (world == nullptr || !world->isFiniteWorld())
    {
        return 3;
    }
    const int blocks = world->getWorldSizeBlocks();
    int scale = 0;
    while (scale < 4 && (128 << scale) < blocks)
    {
        ++scale;
    }
    return scale;
}

int mapHalfExtent(const MapData* mapdata)
{
    int scale = mapdata != nullptr ? mapdata->scale : 0;
    if (scale < 0)
    {
        scale = 0;
    }
    if (scale > 4)
    {
        scale = 4;
    }
    return (128 / 2) << scale;
}

bool mapCoversPosition(const MapData* mapdata, double x, double z)
{
    if (mapdata == nullptr)
    {
        return false;
    }
    const int half = mapHalfExtent(mapdata);
    return x >= static_cast<double>(mapdata->xCenter - half) &&
        x <= static_cast<double>(mapdata->xCenter + half) &&
        z >= static_cast<double>(mapdata->zCenter - half) &&
        z <= static_cast<double>(mapdata->zCenter + half);
}

bool mapIsUntouched(const MapData* mapdata)
{
    if (mapdata == nullptr || mapdata->field_28175_g != 0)
    {
        return false;
    }
    for (std::int8_t color : mapdata->colors)
    {
        if (color != 0)
        {
            return false;
        }
    }
    return true;
}

MapData* assignMapRegion(ItemStack* itemstack, World* world, int centerX, int centerZ)
{
    itemstack->setItemDamage(world->getUniqueDataId("map"));
    const std::string name = "map_" + std::to_string(itemstack->getItemDamage());
    MapData* mapdata = new MapData(name);
    world->setItemData(name, mapdata);
    mapdata->xCenter = centerX;
    mapdata->zCenter = centerZ;
    mapdata->scale = static_cast<std::int8_t>(mapScaleForWorld(world));
    mapdata->dimension = static_cast<std::int8_t>(world->worldProvider->worldType);
    mapdata->markDirty();
    return mapdata;
}

EntityPlayer* mapHolder()
{
    client::Minecraft* minecraft = client::Minecraft::theMinecraft;
    return minecraft != nullptr ? minecraft->thePlayer : nullptr;
}

} // namespace

ItemMap::ItemMap(int i) : ItemMapBase(i)
{
    setMaxStackSize(1);
}

MapData* ItemMap::getMPMapData(short word0, World* world)
{
    std::string s = "map_" + std::to_string(word0);
    MapData* mapdata = static_cast<MapData*>(world->loadItemData("MapData", s));
    if (mapdata == nullptr)
    {
        int i = world->getUniqueDataId("map");
        std::string s1 = "map_" + std::to_string(i);
        mapdata = new MapData(s1);
        world->setItemData(s1, mapdata);
    }
    return mapdata;
}

MapData* ItemMap::getMapData(ItemStack* itemstack, World* world)
{
    std::string s = "map_" + std::to_string(itemstack->getItemDamage());
    MapData* mapdata = static_cast<MapData*>(world->loadItemData("MapData", s));
    if (mapdata == nullptr)
    {
        // A brand new map takes the next free id and its own save data.
        if (world->isFiniteWorld())
        {
            return assignMapRegion(itemstack, world, world->getWorldCenterBlock(), world->getWorldCenterBlock());
        }
        EntityPlayer* holder = mapHolder();
        if (holder != nullptr)
        {
            return assignMapRegion(itemstack, world, RevisionEngine::util::MathHelper::floor_double(holder->posX), RevisionEngine::util::MathHelper::floor_double(holder->posZ));
        }
        return assignMapRegion(itemstack, world, world->getWorldInfo()->getSpawnX(), world->getWorldInfo()->getSpawnZ());
    }
    return mapdata;
}

void ItemMap::updateMapData(World* world, Entity* entity, MapData* mapdata)
{
    if (world->worldProvider->worldType != static_cast<int>(mapdata->dimension))
    {
        return;
    }
    int c = 128;
    int c1 = 128;
    int i = 1 << mapdata->scale;
    int j = mapdata->xCenter;
    int k = mapdata->zCenter;
    int l = RevisionEngine::util::MathHelper::floor_double(entity->posX - static_cast<double>(j)) / i + c / 2;
    int i1 = RevisionEngine::util::MathHelper::floor_double(entity->posZ - static_cast<double>(k)) / i + c1 / 2;
    int j1 = 128 / i;
    if (world->worldProvider->hasNoSky)
    {
        j1 /= 2;
    }
    mapdata->field_28175_g++;
    for (int k1 = (l - j1) + 1; k1 < l + j1; k1++)
    {
        if ((k1 & 0xf) != (mapdata->field_28175_g & 0xf))
        {
            continue;
        }
        int l1 = 255;
        int i2 = 0;
        double d = 0.0;
        for (int j2 = i1 - j1 - 1; j2 < i1 + j1; j2++)
        {
            if (k1 < 0 || j2 < -1 || k1 >= c || j2 >= c1)
            {
                continue;
            }
            int k2 = k1 - l;
            int l2 = j2 - i1;
            bool flag = k2 * k2 + l2 * l2 > (j1 - 2) * (j1 - 2);
            int i3 = ((j / i + k1) - c / 2) * i;
            int j3 = ((k / i + j2) - c1 / 2) * i;
            // Do not draw outside a finite map: console edition skips
            // empty chunks here, while our ocean/void continuation chunks
            // would otherwise paint sea or black beyond the border.
            if (world->isFiniteWorld() && !world->isWithinWorldBounds(i3, j3))
            {
                continue;
            }
            int k3 = 0;
            int l3 = 0;
            int i4 = 0;
            int ai[256] = {0};
            Chunk* chunk = world->getChunkFromBlockCoords(i3, j3);
            if (chunk == nullptr || chunk->isEmpty())
            {
                continue;
            }
            int j4 = i3 & 0xf;
            int k4 = j3 & 0xf;
            int l4 = 0;
            double d1 = 0.0;
            if (world->worldProvider->hasNoSky)
            {
                int i5 = i3 + j3 * 0x389bf;
                i5 = i5 * i5 * 0x1dd6751 + i5 * 11;
                if ((i5 >> 20 & 1) == 0)
                {
                    ai[static_cast<std::size_t>(Block::dirt->blockID)] += 10;
                }
                else
                {
                    ai[static_cast<std::size_t>(Block::stone->blockID)] += 10;
                }
                d1 = 100.0;
            }
            else
            {
                for (int j5 = 0; j5 < i; j5++)
                {
                    for (int l5 = 0; l5 < i; l5++)
                    {
                        int j6 = chunk->getHeightValue(j5 + j4, l5 + k4) + 1;
                        int l6 = 0;
                        if (j6 > 1)
                        {
                            bool flag1 = false;
                            do
                            {
                                flag1 = true;
                                l6 = chunk->getBlockID(j5 + j4, j6 - 1, l5 + k4);
                                if (l6 == 0)
                                {
                                    flag1 = false;
                                }
                                else if (j6 > 0 && l6 > 0 && &Block::blocksList[static_cast<std::size_t>(l6)]->blockMaterial->materialMapColor == &MapColor::airColor)
                                {
                                    flag1 = false;
                                }
                                if (!flag1)
                                {
                                    j6--;
                                    l6 = chunk->getBlockID(j5 + j4, j6 - 1, l5 + k4);
                                }
                            }
                            while (j6 > 0 && !flag1);
                            if (j6 > 0 && l6 != 0 && Block::blocksList[static_cast<std::size_t>(l6)]->blockMaterial->getIsLiquid())
                            {
                                int i7 = j6 - 1;
                                int k7 = 0;
                                do
                                {
                                    k7 = chunk->getBlockID(j5 + j4, i7--, l5 + k4);
                                    l4++;
                                }
                                while (i7 > 0 && k7 != 0 && Block::blocksList[static_cast<std::size_t>(k7)]->blockMaterial->getIsLiquid());
                            }
                        }
                        d1 += static_cast<double>(j6) / static_cast<double>(i * i);
                        ai[static_cast<std::size_t>(l6)]++;
                    }
                }
            }
            l4 /= i * i;
            k3 /= i * i;
            l3 /= i * i;
            i4 /= i * i;
            int k5 = 0;
            int i6 = 0;
            for (int k6 = 0; k6 < 256; k6++)
            {
                if (ai[k6] > k5)
                {
                    i6 = k6;
                    k5 = ai[k6];
                }
            }
            double d2 = ((d1 - d) * 4.0) / static_cast<double>(i + 4) + (static_cast<double>((k1 + j2 & 1)) - 0.5) * 0.40000000000000002;
            std::int8_t byte0 = 1;
            if (d2 > 0.59999999999999998)
            {
                byte0 = 2;
            }
            if (d2 < -0.59999999999999998)
            {
                byte0 = 0;
            }
            int j7 = 0;
            if (i6 > 0)
            {
                const MapColor* mapcolor = &Block::blocksList[static_cast<std::size_t>(i6)]->blockMaterial->materialMapColor;
                if (mapcolor == &MapColor::waterColor)
                {
                    double d3 = static_cast<double>(l4) * 0.10000000000000001 + static_cast<double>((k1 + j2 & 1)) * 0.20000000000000001;
                    byte0 = 1;
                    if (d3 < 0.5)
                    {
                        byte0 = 2;
                    }
                    if (d3 > 0.90000000000000002)
                    {
                        byte0 = 0;
                    }
                }
                j7 = mapcolor->colorIndex;
            }
            d = d1;
            if (j2 < 0 || k2 * k2 + l2 * l2 >= j1 * j1 || flag && (k1 + j2 & 1) == 0)
            {
                continue;
            }
            std::int8_t byte1 = mapdata->colors[static_cast<std::size_t>(k1 + j2 * c)];
            std::int8_t byte2 = static_cast<std::int8_t>(j7 * 4 + byte0);
            if (byte1 == byte2)
            {
                continue;
            }
            if (l1 > j2)
            {
                l1 = j2;
            }
            if (i2 < j2)
            {
                i2 = j2;
            }
            mapdata->colors[static_cast<std::size_t>(k1 + j2 * c)] = byte2;
        }
        if (l1 <= i2)
        {
            mapdata->func_28170_a(k1, l1, i2);
        }
    }
}

void ItemMap::onUpdate(ItemStack* itemstack, World* world, Entity* entity, int i, bool flag)
{
    (void)i;
    if (world->multiplayerWorld)
    {
        return;
    }
    MapData* mapdata = getMapData(itemstack, world);
    if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
    {
        EntityPlayer* entityplayer = static_cast<EntityPlayer*>(entity);
        if (!world->isFiniteWorld() && mapIsUntouched(mapdata) &&
            !mapCoversPosition(mapdata, entityplayer->posX, entityplayer->posZ))
        {
            mapdata = assignMapRegion(itemstack, world, RevisionEngine::util::MathHelper::floor_double(entityplayer->posX), RevisionEngine::util::MathHelper::floor_double(entityplayer->posZ));
        }
        mapdata->func_28169_a(entityplayer, itemstack);
    }
    if (flag)
    {
        updateMapData(world, entity, mapdata);
    }
}

void ItemMap::onCreated(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    itemstack->setItemDamage(world->getUniqueDataId("map"));
    std::string s = "map_" + std::to_string(itemstack->getItemDamage());
    MapData* mapdata = new MapData(s);
    world->setItemData(s, mapdata);
    if (world->isFiniteWorld())
    {
        mapdata->xCenter = world->getWorldCenterBlock();
        mapdata->zCenter = world->getWorldCenterBlock();
    }
    else
    {
        mapdata->xCenter = RevisionEngine::util::MathHelper::floor_double(entityplayer->posX);
        mapdata->zCenter = RevisionEngine::util::MathHelper::floor_double(entityplayer->posZ);
    }
    mapdata->scale = static_cast<std::int8_t>(mapScaleForWorld(world));
    mapdata->dimension = static_cast<std::int8_t>(world->worldProvider->worldType);
    mapdata->markDirty();
}

} // namespace RevisionEngine
