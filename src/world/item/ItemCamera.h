#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Places a camera that takes a picture of the world.
class ItemCamera : public Item
{
public:
    explicit ItemCamera(int i);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
