#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class ItemStack;

// Bottle o' enchanting that releases experience.
class ItemExpBottle : public Item
{
public:
    ItemExpBottle(int i);

    bool hasEffect(ItemStack* itemstack) override;
    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
