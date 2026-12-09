#pragma once

#include "world/item/ItemFood.h"

namespace RevisionEngine
{

class ItemStack;

class ItemAppleGold : public ItemFood
{
public:
    ItemAppleGold(int i, int j, float f, bool flag);

    bool hasEffect(ItemStack* itemstack) override;
    EnumRarity getRarity(ItemStack* itemstack) override;
};

} // namespace RevisionEngine
