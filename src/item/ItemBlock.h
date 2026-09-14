#pragma once

#include "item/Item.h"

#include <string>

namespace RevisionEngine
{

class ItemBlock : public Item
{
public:
    ItemBlock(int i);

    int getBlockID();

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;

    std::string getItemNameIS(ItemStack* itemstack) override;
    std::string getItemName() override;

private:
    int blockID;
};

} // namespace RevisionEngine
