#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Places a minecart, chest cart or furnace cart.
class ItemMinecart : public Item
{
public:
    int minecartType;

    ItemMinecart(int i, int j);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
