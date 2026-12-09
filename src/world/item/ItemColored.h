#pragma once

#include "world/item/ItemBlock.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

// Block item that applies a color to its block.
class ItemColored : public ItemBlock
{
public:
    ItemColored(int i, bool flag);

    int getColorFromDamage(int i, int j) override;
    int getIconFromDamage(int i) override;
    int getMetadata(int i) override;
    ItemColored* setBlockNames(const std::vector<std::string>& as);
    std::string getItemNameIS(ItemStack* itemstack) override;

private:
    Block* blockRef;
    std::vector<std::string> blockNames;
};

} // namespace RevisionEngine
