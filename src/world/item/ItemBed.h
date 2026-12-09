#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Places a bed and links its two halves.
class ItemBed : public Item
{
public:
    ItemBed(int i);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
