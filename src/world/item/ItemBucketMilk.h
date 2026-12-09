#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Milk bucket that clears all potion effects.
class ItemBucketMilk : public Item
{
public:
    ItemBucketMilk(int i);

    int getMaxItemUseDuration(ItemStack* itemstack) override;
    EnumAction getItemUseAction(ItemStack* itemstack) override;
    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
    ItemStack* onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
