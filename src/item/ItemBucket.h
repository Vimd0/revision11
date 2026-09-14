#pragma once

#include "item/Item.h"

namespace RevisionEngine
{

class ItemBucket : public Item
{
public:
    ItemBucket(int i, int j);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;

private:
    int isFull;
};

} // namespace RevisionEngine
