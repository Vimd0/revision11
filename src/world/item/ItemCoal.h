#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Coal or charcoal item, chosen by damage value.
class ItemCoal : public Item
{
public:
    ItemCoal(int i);

    std::string getItemNameIS(ItemStack* itemstack) override;
};

} // namespace RevisionEngine
