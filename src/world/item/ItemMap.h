#pragma once

#include "world/item/ItemMapBase.h"

namespace RevisionEngine
{

class Entity;
class EntityPlayer;
class ItemStack;
class MapData;
class World;

// Map that records and draws explored terrain.
class ItemMap : public ItemMapBase
{
public:
    ItemMap(int i);

    static MapData* getMPMapData(short word0, World* world);
    MapData* getMapData(ItemStack* itemstack, World* world);
    void updateMapData(World* world, Entity* entity, MapData* mapdata);
    void onUpdate(ItemStack* itemstack, World* world, Entity* entity, int i, bool flag) override;
    void onCreated(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
