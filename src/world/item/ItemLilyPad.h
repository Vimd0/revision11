#pragma once

#include "world/item/ItemColored.h"

namespace RevisionEngine
{

// Places a lily pad on water.
class ItemLilyPad : public ItemColored
{
public:
    ItemLilyPad(int i);

    int getColorFromDamage(int i, int j) override;
    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
