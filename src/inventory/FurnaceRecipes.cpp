#include "inventory/FurnaceRecipes.h"

#include "block/Block.h"
#include "item/Item.h"
#include "item/ItemStack.h"

namespace RevisionEngine
{

FurnaceRecipes* FurnaceRecipes::smelting()
{
    static FurnaceRecipes smeltingBase;
    return &smeltingBase;
}

FurnaceRecipes::FurnaceRecipes()
{
    addSmelting(Block::oreIron->blockID, new ItemStack(Item::ingotIron));
    addSmelting(Block::oreGold->blockID, new ItemStack(Item::ingotGold));
    addSmelting(Block::oreDiamond->blockID, new ItemStack(Item::diamond));
    addSmelting(Block::sand->blockID, new ItemStack(Block::glass));
    addSmelting(Item::porkRaw->shiftedIndex, new ItemStack(Item::porkCooked));
    addSmelting(Item::beefRaw->shiftedIndex, new ItemStack(Item::beefCooked));
    addSmelting(Item::chickenRaw->shiftedIndex, new ItemStack(Item::chickenCooked));
    addSmelting(Item::fishRaw->shiftedIndex, new ItemStack(Item::fishCooked));
    addSmelting(Block::cobblestone->blockID, new ItemStack(Block::stone));
    addSmelting(Item::clay->shiftedIndex, new ItemStack(Item::brick));
    addSmelting(Block::cactus->blockID, new ItemStack(Item::dyePowder, 1, 2));
    addSmelting(Block::wood->blockID, new ItemStack(Item::coal, 1, 1));
    addSmelting(Block::oreCoal->blockID, new ItemStack(Item::coal));
    addSmelting(Block::oreRedstone->blockID, new ItemStack(Item::redstone));
    addSmelting(Block::oreLapis->blockID, new ItemStack(Item::dyePowder, 1, 4));
}

void FurnaceRecipes::addSmelting(int i, ItemStack* itemstack)
{
    smeltingList[i] = itemstack;
}

ItemStack* FurnaceRecipes::getSmeltingResult(int i)
{
    const std::map<int, ItemStack*>::iterator it = smeltingList.find(i);
    if (it == smeltingList.end())
    {
        return nullptr;
    }
    return it->second;
}

std::map<int, ItemStack*>& FurnaceRecipes::getSmeltingList()
{
    return smeltingList;
}

} // namespace RevisionEngine
