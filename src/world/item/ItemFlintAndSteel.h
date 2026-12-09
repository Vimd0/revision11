#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Flint and steel that lights fire and nether portals.
class ItemFlintAndSteel : public Item
{
public:
    ItemFlintAndSteel(int i);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
