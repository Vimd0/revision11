#pragma once

#include "world/item/ItemTool.h"

#include <vector>

namespace RevisionEngine
{

// Axe that cuts wood quickly and deals tool damage.
class ItemAxe : public ItemTool
{
public:
    ItemAxe(int i, EnumToolMaterial enumtoolmaterial);

    float getStrVsBlock(ItemStack* itemstack, Block* block) override;

private:
    static std::vector<Block*> blocksEffectiveAgainst;
};

} // namespace RevisionEngine
