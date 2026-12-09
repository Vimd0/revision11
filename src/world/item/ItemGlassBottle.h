#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Empty bottle used to collect water.
class ItemGlassBottle : public Item
{
public:
    ItemGlassBottle(int i);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
