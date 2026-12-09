#include "world/item/crafting/FurnaceRecipes.h"

#include "world/level/block/Block.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

namespace RevisionEngine
{

FurnaceRecipes* FurnaceRecipes::smelting()
{
    static FurnaceRecipes smeltingBase;
    return &smeltingBase;
}

FurnaceRecipes::FurnaceRecipes()
{
    addSmelting(Block::oreIron->blockID, new ItemStack(Item::ingotIron), 0.7f);
    addSmelting(Block::oreGold->blockID, new ItemStack(Item::ingotGold), 1.0f);
    addSmelting(Block::oreDiamond->blockID, new ItemStack(Item::diamond), 1.0f);
    addSmelting(Block::sand->blockID, new ItemStack(Block::glass), 0.1f);
    addSmelting(Item::porkRaw->shiftedIndex, new ItemStack(Item::porkCooked), 0.35f);
    addSmelting(Item::beefRaw->shiftedIndex, new ItemStack(Item::beefCooked), 0.35f);
    addSmelting(Item::chickenRaw->shiftedIndex, new ItemStack(Item::chickenCooked), 0.35f);
    addSmelting(Item::fishRaw->shiftedIndex, new ItemStack(Item::fishCooked), 0.35f);
    addSmelting(Block::cobblestone->blockID, new ItemStack(Block::stone), 0.1f);
    addSmelting(Item::clay->shiftedIndex, new ItemStack(Item::brick), 0.3f);
    addSmelting(Block::cactus->blockID, new ItemStack(Item::dyePowder, 1, 2), 0.2f);
    addSmelting(Block::wood->blockID, new ItemStack(Item::coal, 1, 1), 0.15f);
    addSmelting(Block::netherrack->blockID, new ItemStack(Item::netherrackBrick), 0.1f);
    addSmelting(Block::oreCoal->blockID, new ItemStack(Item::coal), 0.1f);
    addSmelting(Block::oreRedstone->blockID, new ItemStack(Item::redstone), 0.7f);
    addSmelting(Block::oreLapis->blockID, new ItemStack(Item::dyePowder, 1, 4), 0.2f);
}

void FurnaceRecipes::addSmelting(int i, ItemStack* itemstack, float f)
{
    smeltingList[i] = itemstack;
    experienceList[itemstack->itemID] = f;
}

ItemStack* FurnaceRecipes::getSmeltingResult(int i)
{
    const std::map<int, ItemStack*>::iterator it = smeltingList.find(i);
    if (it == smeltingList.end())
    {
        return nullptr;
    }
    if (BetaContent::isCurrentWorldBeta() && !BetaContent::isAllowedStack(it->second))
    {
        return nullptr;
    }
    if (PocketContent::isCurrentWorldPocket() && !PocketContent::isAllowedStack(it->second))
    {
        return nullptr;
    }
    return it->second;
}

std::map<int, ItemStack*>& FurnaceRecipes::getSmeltingList()
{
    return smeltingList;
}

float FurnaceRecipes::getExperience(int i)
{
    const std::map<int, float>::const_iterator it = experienceList.find(i);
    if (it == experienceList.end())
    {
        return 0.0f;
    }
    return it->second;
}

} // namespace RevisionEngine
