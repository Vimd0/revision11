#include "item/ItemAxe.h"

#include "block/Block.h"
#include "item/ItemStack.h"
#include "block/Material.h"
#include "world/BetaContent.h"

namespace RevisionEngine
{

std::vector<Block*> ItemAxe::blocksEffectiveAgainst{};

ItemAxe::ItemAxe(int i, EnumToolMaterial enumtoolmaterial) : ItemTool(i, 3, enumtoolmaterial, blocksEffectiveAgainst)
{
    if (blocksEffectiveAgainst.empty())
    {
        blocksEffectiveAgainst = {Block::planks, Block::bookShelf, Block::wood, Block::chest, Block::stairDouble, Block::stairSingle, Block::pumpkin, Block::pumpkinLantern};
    }
}

float ItemAxe::getStrVsBlock(ItemStack* itemstack, Block* block)
{
    if (BetaContent::isCurrentWorldBeta())
    {
        if (block == Block::planks || block == Block::bookShelf || block == Block::wood || block == Block::chest)
        {
            return efficiencyOnProperMaterial;
        }
        return 1.0f;
    }
    if (block != nullptr && block->blockMaterial == Material::wood)
    {
        return efficiencyOnProperMaterial;
    }
    return ItemTool::getStrVsBlock(itemstack, block);
}

} // namespace RevisionEngine
