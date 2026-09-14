#pragma once

#include "item/Item.h"

namespace RevisionEngine
{

class ItemEnderPearl : public Item
{
public:
    ItemEnderPearl(int i);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
