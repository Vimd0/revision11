#pragma once

#include "world/item/ItemColored.h"

namespace RevisionEngine
{

class ItemLilyPad : public ItemColored
{
public:
    ItemLilyPad(int i);

    int getColorFromDamage(int i, int j) override;
    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
