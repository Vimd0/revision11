#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class ItemStack;
class World;
class EntityHanging;

// Places a hanging entity such as a painting.
class ItemHangingEntity : public Item
{
public:
    ItemHangingEntity(int i, int frameType);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;

private:
    EntityHanging* createHangingEntity(World* world, int x, int y, int z, int dir);
    int hangingEntityType;
};

} // namespace RevisionEngine
