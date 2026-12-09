#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Ender pearl that teleports the thrower.
class ItemEnderPearl : public Item
{
public:
    ItemEnderPearl(int i);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
