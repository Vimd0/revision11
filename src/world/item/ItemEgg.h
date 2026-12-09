#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Egg that can be thrown to spawn a chicken.
class ItemEgg : public Item
{
public:
    ItemEgg(int i);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
