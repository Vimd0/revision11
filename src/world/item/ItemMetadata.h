#pragma once

#include "world/item/ItemBlock.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

// Block item whose damage value picks the block variant.
class ItemMetadata : public ItemBlock
{
public:
    ItemMetadata(int i, Block* block);

    int getIconFromDamage(int i) override;
    int getMetadata(int i) override;

    ItemMetadata* setBlockNames(const std::vector<std::string>& as);
    std::string getItemNameIS(ItemStack* itemstack) override;

private:
    Block* field_35437_a;
    std::vector<std::string> blockNames;
};

} // namespace RevisionEngine
