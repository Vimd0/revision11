#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Redstone dust that places redstone wire.
class ItemRedstone : public Item
{
public:
    ItemRedstone(int i);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
