#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Bow that fires arrows and uses durability.
class ItemBow : public Item
{
public:
    ItemBow(int i);

    int getMaxItemUseDuration(ItemStack* itemstack) override;
    EnumAction getItemUseAction(ItemStack* itemstack) override;
    int getItemEnchantability() override;
    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
    ItemStack* onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
    void onPlayerStoppedUsing(ItemStack* itemstack, World* world, EntityPlayer* entityplayer, int i) override;
};

} // namespace RevisionEngine
