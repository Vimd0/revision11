#pragma once

#include "world/item/ItemFood.h"

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;
class World;

// Mushroom stew that feeds the player and returns a bowl.
class ItemSoup : public ItemFood
{
public:
    ItemSoup(int i, int j);

    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
    ItemStack* onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
