#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class ItemStack;

// Spawn egg that creates the stored mob type.
class ItemMonsterPlacer : public Item
{
public:
    ItemMonsterPlacer(int i);

    std::string getItemDisplayName(ItemStack* itemstack) override;
    int getColorFromDamage(int i, int j) override;
    bool func_46058_c() override;
    int func_46057_a(int i, int j) override;
    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
