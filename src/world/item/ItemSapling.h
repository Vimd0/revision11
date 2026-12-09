#pragma once

#include "world/item/ItemBlock.h"

#include <string>

namespace RevisionEngine
{

class ItemSapling : public ItemBlock
{
public:
    ItemSapling(int i);

    int getMetadata(int i) override;
    int getIconFromDamage(int i) override;
    std::string getItemNameIS(ItemStack* itemstack) override;
};

} // namespace RevisionEngine
