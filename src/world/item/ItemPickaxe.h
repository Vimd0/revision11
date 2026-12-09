#pragma once

#include "world/item/ItemTool.h"

#include <vector>

namespace RevisionEngine
{

// Pickaxe that mines stone and ores.
class ItemPickaxe : public ItemTool
{
public:
    ItemPickaxe(int i, EnumToolMaterial enumtoolmaterial);

    bool canHarvestBlock(Block* block) override;
    float getStrVsBlock(ItemStack* itemstack, Block* block) override;

private:
    static std::vector<Block*> blocksEffectiveAgainst;
};

} // namespace RevisionEngine
