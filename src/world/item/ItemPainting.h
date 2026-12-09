#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class ItemPainting : public Item
{
public:
    ItemPainting(int i);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
