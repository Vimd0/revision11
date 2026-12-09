#pragma once

#include "world/item/ItemBlock.h"

#include <string>

namespace RevisionEngine
{

// Leaves item that keeps the tree species.
class ItemLeaves : public ItemBlock
{
public:
    ItemLeaves(int i);

    int getMetadata(int i) override;
    int getIconFromDamage(int i) override;
    int getColorFromDamage(int i, int j) override;

    std::string getItemNameIS(ItemStack* itemstack) override;
};

} // namespace RevisionEngine
