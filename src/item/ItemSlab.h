#pragma once

#include "item/ItemBlock.h"

#include <string>

namespace RevisionEngine
{

class ItemSlab : public ItemBlock
{
public:
    ItemSlab(int i);

    int getIconFromDamage(int i) override;
    int getMetadata(int i) override;
    std::string getItemNameIS(ItemStack* itemstack) override;
    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
