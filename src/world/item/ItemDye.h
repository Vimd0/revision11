#pragma once

#include "world/item/Item.h"

#include <array>
#include <string>

namespace RevisionEngine
{

class ItemStack;

// Dye that colors wool and sheep.
class ItemDye : public Item
{
public:
    static const std::array<std::string, 16> dyeColorNames;
    static const std::array<int, 16> dyeColors;

    ItemDye(int i);

    int getIconFromDamage(int i) override;
    std::string getItemNameIS(ItemStack* itemstack) override;
    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
    void useItemOnEntity(ItemStack* itemstack, EntityLiving* entityliving) override;
};

} // namespace RevisionEngine
