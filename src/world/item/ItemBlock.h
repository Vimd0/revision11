#pragma once

#include "world/item/Item.h"

#include <string>

namespace RevisionEngine
{

// Places the block that it represents.
class ItemBlock : public Item
{
public:
    ItemBlock(int i);

    int getBlockID();

    int getIconFromDamage(int i) override;

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;

    std::string getItemNameIS(ItemStack* itemstack) override;
    std::string getItemName() override;

private:
    int blockID;
};

} // namespace RevisionEngine
