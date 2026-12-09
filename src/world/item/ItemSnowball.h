#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class ItemSnowball : public Item
{
public:
    ItemSnowball(int i);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
