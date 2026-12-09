#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class ItemEgg : public Item
{
public:
    ItemEgg(int i);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
