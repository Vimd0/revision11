#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Fishing rod that casts a bobber and reels in loot.
class ItemFishingRod : public Item
{
public:
    ItemFishingRod(int i);

    bool isFull3D() override;
    bool shouldRotateAroundWhenRendering() override;
    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
