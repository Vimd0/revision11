#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Places a sign with editable text.
class ItemSign : public Item
{
public:
    ItemSign(int i);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
