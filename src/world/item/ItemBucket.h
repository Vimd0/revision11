#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Bucket that collects or places a fluid.
class ItemBucket : public Item
{
public:
    ItemBucket(int i, int j);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
    bool isLiquidClipItem() const override;

private:
    int isFull;
};

} // namespace RevisionEngine
