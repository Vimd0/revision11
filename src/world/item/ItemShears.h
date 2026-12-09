#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Shears that cut leaves, wool and tall grass.
class ItemShears : public Item
{
public:
    ItemShears(int i);

    bool onBlockDestroyed(ItemStack* itemstack, int i, int j, int k, int l, EntityLiving* entityliving) override;
    bool canHarvestBlock(Block* block) override;
    float getStrVsBlock(ItemStack* itemstack, Block* block) override;
};

} // namespace RevisionEngine
