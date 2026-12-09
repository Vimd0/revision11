#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Snowball that can be thrown to knock back mobs.
class ItemSnowball : public Item
{
public:
    ItemSnowball(int i);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
