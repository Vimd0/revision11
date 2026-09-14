#pragma once

#include "item/ItemFood.h"

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;
class World;

class ItemSoup : public ItemFood
{
public:
    ItemSoup(int i, int j);

    ItemStack* onFoodEaten(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
