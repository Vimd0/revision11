#pragma once

#include "item/Item.h"

namespace RevisionEngine
{

class ItemGlassBottle : public Item
{
public:
    ItemGlassBottle(int i);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
