#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Places a boat on water.
class ItemBoat : public Item
{
public:
    ItemBoat(int i);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
