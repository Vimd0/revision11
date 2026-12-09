#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class ItemEnderEye : public Item
{
public:
    ItemEnderEye(int i);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
