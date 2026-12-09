#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class ItemCamera : public Item
{
public:
    explicit ItemCamera(int i);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
