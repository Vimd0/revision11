#include "world/item/ItemPickaxe.h"

#include "world/level/block/Block.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"

namespace RevisionEngine
{

std::vector<Block*> ItemPickaxe::blocksEffectiveAgainst{};

ItemPickaxe::ItemPickaxe(int i, EnumToolMaterial enumtoolmaterial) : ItemTool(i, 2, enumtoolmaterial, blocksEffectiveAgainst)
{
    if (blocksEffectiveAgainst.empty())
    {
        blocksEffectiveAgainst = {Block::cobblestone, Block::stairDouble, Block::stairSingle, Block::stone, Block::sandStone, Block::cobblestoneMossy, Block::oreIron, Block::blockSteel, Block::oreCoal, Block::blockGold, Block::oreGold, Block::oreDiamond, Block::blockDiamond, Block::ice, Block::netherrack, Block::oreLapis, Block::blockLapis, Block::oreRedstone, Block::oreRedstoneGlowing, Block::rail, Block::railDetector, Block::railPowered};
    }
}

bool ItemPickaxe::canHarvestBlock(Block* block)
{
    if (block == Block::obsidian)
    {
        return enumToolMaterialHarvestLevel(toolMaterial) == 3;
    }
    if (block == Block::blockDiamond || block == Block::oreDiamond)
    {
        return enumToolMaterialHarvestLevel(toolMaterial) >= 2;
    }
    if (block == Block::blockGold || block == Block::oreGold)
    {
        return enumToolMaterialHarvestLevel(toolMaterial) >= 2;
    }
    if (block == Block::blockSteel || block == Block::oreIron)
    {
        return enumToolMaterialHarvestLevel(toolMaterial) >= 1;
    }
    if (block == Block::blockLapis || block == Block::oreLapis)
    {
        return enumToolMaterialHarvestLevel(toolMaterial) >= 1;
    }
    if (block == Block::oreRedstone || block == Block::oreRedstoneGlowing)
    {
        return enumToolMaterialHarvestLevel(toolMaterial) >= 2;
    }
    if (block->blockMaterial == Material::rock)
    {
        return true;
    }
    return block->blockMaterial == Material::iron;
}

float ItemPickaxe::getStrVsBlock(ItemStack* itemstack, Block* block)
{
    if (block != nullptr && (block->blockMaterial == Material::iron || block->blockMaterial == Material::rock))
    {
        return efficiencyOnProperMaterial;
    }
    return ItemTool::getStrVsBlock(itemstack, block);
}

} // namespace RevisionEngine
