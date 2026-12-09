#pragma once

#include "world/item/ItemBlock.h"

#include <string>

namespace RevisionEngine
{

// Wool item that keeps its color in the damage value.
class ItemCloth : public ItemBlock
{
public:
    ItemCloth(int i);

    int getIconFromDamage(int i) override;
    int getMetadata(int i) override;
    std::string getItemNameIS(ItemStack* itemstack) override;
};

} // namespace RevisionEngine
