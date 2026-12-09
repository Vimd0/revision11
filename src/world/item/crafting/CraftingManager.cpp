#include "world/item/crafting/CraftingManager.h"

#include "world/level/block/Block.h"
#include "world/item/crafting/IRecipe.h"
#include "world/inventory/InventoryCrafting.h"
#include "world/item/Item.h"
#include "world/item/ItemMap.h"
#include "world/item/ItemStack.h"
#include "world/item/crafting/RecipeSorter.h"
#include "world/item/crafting/RecipesArmor.h"
#include "world/item/crafting/RecipesCrafting.h"
#include "world/item/crafting/RecipesDyes.h"
#include "world/item/crafting/RecipesFood.h"
#include "world/item/crafting/RecipesIngots.h"
#include "world/item/crafting/RecipesTools.h"
#include "world/item/crafting/RecipesWeapons.h"
#include "world/item/crafting/ShapedRecipes.h"
#include "world/item/crafting/ShapelessRecipes.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

#include <algorithm>
#include <cstddef>
#include <cstdio>

#include "platform/AppPlatform.h"
#include <map>
#include <string>

namespace RevisionEngine
{

CraftingManager* CraftingManager::getInstance()
{
    static CraftingManager instance;
    return &instance;
}

CraftingManager::CraftingManager()
{
    RecipesTools().addRecipes(*this);
    RecipesWeapons().addRecipes(*this);
    RecipesIngots().addRecipes(*this);
    RecipesFood().addRecipes(*this);
    RecipesCrafting().addRecipes(*this);
    RecipesArmor().addRecipes(*this);
    RecipesDyes().addRecipes(*this);

    addRecipe(new ItemStack(Item::paper, 3), { RecipeObject("###"), RecipeObject('#', Item::reed), });
    addRecipe(new ItemStack(Item::book, 1), { RecipeObject("#"), RecipeObject("#"), RecipeObject("#"), RecipeObject('#', Item::paper), });
    addRecipe(new ItemStack(Block::fence, 2), { RecipeObject("###"), RecipeObject("###"), RecipeObject('#', Item::stick), });
    addRecipe(new ItemStack(Block::netherFence, 6), { RecipeObject("###"), RecipeObject("###"), RecipeObject('#', Block::netherBrick), });
    addRecipe(new ItemStack(Block::fenceGate, 1), { RecipeObject("#W#"), RecipeObject("#W#"), RecipeObject('#', Item::stick), RecipeObject('W', Block::planks), });
    addRecipe(new ItemStack(Block::jukebox, 1), { RecipeObject("###"), RecipeObject("#X#"), RecipeObject("###"), RecipeObject('#', Block::planks), RecipeObject('X', Item::diamond), });
    addRecipe(new ItemStack(Block::music, 1), { RecipeObject("###"), RecipeObject("#X#"), RecipeObject("###"), RecipeObject('#', Block::planks), RecipeObject('X', Item::redstone), });
    addRecipe(new ItemStack(Block::bookShelf, 1), { RecipeObject("###"), RecipeObject("XXX"), RecipeObject("###"), RecipeObject('#', Block::planks), RecipeObject('X', Item::book), });
    addRecipe(new ItemStack(Block::blockSnow, 1), { RecipeObject("##"), RecipeObject("##"), RecipeObject('#', Item::snowball), });
    addRecipe(new ItemStack(Block::blockClay, 1), { RecipeObject("##"), RecipeObject("##"), RecipeObject('#', Item::clay), });
    addRecipe(new ItemStack(Block::brick, 1), { RecipeObject("##"), RecipeObject("##"), RecipeObject('#', Item::brick), });
    addRecipe(new ItemStack(Block::glowStone, 1), { RecipeObject("##"), RecipeObject("##"), RecipeObject('#', Item::lightStoneDust), });
    addRecipe(new ItemStack(Block::cloth, 1), { RecipeObject("##"), RecipeObject("##"), RecipeObject('#', Item::silk), });
    addRecipe(new ItemStack(Block::tnt, 1), { RecipeObject("X#X"), RecipeObject("#X#"), RecipeObject("X#X"), RecipeObject('X', Item::gunpowder), RecipeObject('#', Block::sand), });
    addRecipe(new ItemStack(Block::stairSingle, 3, 3), { RecipeObject("###"), RecipeObject('#', Block::cobblestone), });
    addRecipe(new ItemStack(Block::stairSingle, 3, 0), { RecipeObject("###"), RecipeObject('#', Block::stone), });
    addRecipe(new ItemStack(Block::stairSingle, 3, 1), { RecipeObject("###"), RecipeObject('#', Block::sandStone), });
    addRecipe(new ItemStack(Block::stairSingle, 3, 4), { RecipeObject("###"), RecipeObject('#', Block::brick), });
    addRecipe(new ItemStack(Block::stairSingle, 3, 5), { RecipeObject("###"), RecipeObject('#', Block::stoneBrick), });
    addRecipe(new ItemStack(Block::woodSingleSlab, 6, 0), { RecipeObject("###"), RecipeObject('#', new ItemStack(Block::planks, 1, 0)), });
    addRecipe(new ItemStack(Block::woodSingleSlab, 6, 1), { RecipeObject("###"), RecipeObject('#', new ItemStack(Block::planks, 1, 1)), });
    addRecipe(new ItemStack(Block::woodSingleSlab, 6, 2), { RecipeObject("###"), RecipeObject('#', new ItemStack(Block::planks, 1, 2)), });
    addRecipe(new ItemStack(Block::stairSingle, 3, 2), { RecipeObject("###"), RecipeObject('#', new ItemStack(Block::planks, 1, -1)), }, true); // Beta's wooden slab uses Block.stairSingle metadata 2.
    addRecipe(new ItemStack(Block::woodenButton, 1), { RecipeObject("#"), RecipeObject('#', Block::planks), });
    addRecipe(new ItemStack(Block::ladder, 2), { RecipeObject("# #"), RecipeObject("###"), RecipeObject("# #"), RecipeObject('#', Item::stick), });
    addRecipe(new ItemStack(Item::doorWood, 1), { RecipeObject("##"), RecipeObject("##"), RecipeObject("##"), RecipeObject('#', Block::planks), });
    addRecipe(new ItemStack(Block::trapdoor, 2), { RecipeObject("###"), RecipeObject("###"), RecipeObject('#', Block::planks), });
    addRecipe(new ItemStack(Item::doorSteel, 1), { RecipeObject("##"), RecipeObject("##"), RecipeObject("##"), RecipeObject('#', Item::ingotIron), });
    addRecipe(new ItemStack(Item::sign, 1), { RecipeObject("###"), RecipeObject("###"), RecipeObject(" X "), RecipeObject('#', Block::planks), RecipeObject('X', Item::stick), });
    addRecipe(new ItemStack(Item::cake, 1), { RecipeObject("AAA"), RecipeObject("BEB"), RecipeObject("CCC"), RecipeObject('A', Item::bucketMilk), RecipeObject('B', Item::sugar), RecipeObject('C', Item::wheat), RecipeObject('E', Item::egg), });
    addRecipe(new ItemStack(Item::sugar, 1), { RecipeObject("#"), RecipeObject('#', Item::reed), });
    addRecipe(new ItemStack(Block::planks, 4, 0), { RecipeObject("#"), RecipeObject('#', new ItemStack(Block::wood, 1, 0)), });
    addRecipe(new ItemStack(Block::planks, 4, 0), { RecipeObject("#"), RecipeObject('#', new ItemStack(Block::wood, 1, -1)), }, true); // Beta has one planks block, so every log variant makes base planks.
    addRecipe(new ItemStack(Block::planks, 4, 1), { RecipeObject("#"), RecipeObject('#', new ItemStack(Block::wood, 1, 1)), });
    addRecipe(new ItemStack(Block::planks, 4, 2), { RecipeObject("#"), RecipeObject('#', new ItemStack(Block::wood, 1, 2)), });
    addRecipe(new ItemStack(Item::stick, 4), { RecipeObject("#"), RecipeObject("#"), RecipeObject('#', Block::planks), });
    addRecipe(new ItemStack(Block::torchWood, 4), { RecipeObject("X"), RecipeObject("#"), RecipeObject('X', Item::coal), RecipeObject('#', Item::stick), });
    addRecipe(new ItemStack(Block::torchWood, 4), { RecipeObject("X"), RecipeObject("#"), RecipeObject('X', new ItemStack(Item::coal, 1, 1)), RecipeObject('#', Item::stick), });
    addRecipe(new ItemStack(Item::bowlEmpty, 4), { RecipeObject("# #"), RecipeObject(" # "), RecipeObject('#', Block::planks), });
    addRecipe(new ItemStack(Item::glassBottle, 3), { RecipeObject("# #"), RecipeObject(" # "), RecipeObject('#', Block::glass), });
    addRecipe(new ItemStack(Block::rail, 16), { RecipeObject("X X"), RecipeObject("X#X"), RecipeObject("X X"), RecipeObject('X', Item::ingotIron), RecipeObject('#', Item::stick), });
    addRecipe(new ItemStack(Block::railPowered, 6), { RecipeObject("X X"), RecipeObject("X#X"), RecipeObject("XRX"), RecipeObject('X', Item::ingotGold), RecipeObject('R', Item::redstone), RecipeObject('#', Item::stick), });
    addRecipe(new ItemStack(Block::railDetector, 6), { RecipeObject("X X"), RecipeObject("X#X"), RecipeObject("XRX"), RecipeObject('X', Item::ingotIron), RecipeObject('R', Item::redstone), RecipeObject('#', Block::pressurePlateStone), });
    addRecipe(new ItemStack(Item::minecartEmpty, 1), { RecipeObject("# #"), RecipeObject("###"), RecipeObject('#', Item::ingotIron), });
    addRecipe(new ItemStack(Item::cauldron, 1), { RecipeObject("# #"), RecipeObject("# #"), RecipeObject("###"), RecipeObject('#', Item::ingotIron), });
    addRecipe(new ItemStack(Item::brewingStand, 1), { RecipeObject(" B "), RecipeObject("###"), RecipeObject('#', Block::cobblestone), RecipeObject('B', Item::blazeRod), });
    addRecipe(new ItemStack(Block::pumpkinLantern, 1), { RecipeObject("A"), RecipeObject("B"), RecipeObject('A', Block::pumpkin), RecipeObject('B', Block::torchWood), });
    addRecipe(new ItemStack(Item::minecartCrate, 1), { RecipeObject("A"), RecipeObject("B"), RecipeObject('A', Block::chest), RecipeObject('B', Item::minecartEmpty), });
    addRecipe(new ItemStack(Item::minecartPowered, 1), { RecipeObject("A"), RecipeObject("B"), RecipeObject('A', Block::stoneOvenIdle), RecipeObject('B', Item::minecartEmpty), });
    addRecipe(new ItemStack(Item::boat, 1), { RecipeObject("# #"), RecipeObject("###"), RecipeObject('#', Block::planks), });
    addRecipe(new ItemStack(Item::bucketEmpty, 1), { RecipeObject("# #"), RecipeObject(" # "), RecipeObject('#', Item::ingotIron), });
    addRecipe(new ItemStack(Item::flintAndSteel, 1), { RecipeObject("A "), RecipeObject(" B"), RecipeObject('A', Item::ingotIron), RecipeObject('B', Item::flint), });
    addRecipe(new ItemStack(Item::bread, 1), { RecipeObject("###"), RecipeObject('#', Item::wheat), });
    addRecipe(new ItemStack(Block::stairCompactPlanks, 4), { RecipeObject("#  "), RecipeObject("## "), RecipeObject("###"), RecipeObject('#', new ItemStack(Block::planks, 1, 0)), });
    addRecipe(new ItemStack(Block::stairCompactPlanks, 4), { RecipeObject("#  "), RecipeObject("## "), RecipeObject("###"), RecipeObject('#', new ItemStack(Block::planks, 1, -1)), }, true); // Beta has one wooden-stairs block and accepts any wood type.
    addRecipe(new ItemStack(Block::stairsWoodSpruce, 4), { RecipeObject("#  "), RecipeObject("## "), RecipeObject("###"), RecipeObject('#', new ItemStack(Block::planks, 1, 1)), });
    addRecipe(new ItemStack(Block::stairsWoodBirch, 4), { RecipeObject("#  "), RecipeObject("## "), RecipeObject("###"), RecipeObject('#', new ItemStack(Block::planks, 1, 2)), });
    addRecipe(new ItemStack(Item::fishingRod, 1), { RecipeObject("  #"), RecipeObject(" #X"), RecipeObject("# X"), RecipeObject('#', Item::stick), RecipeObject('X', Item::silk), });
    addRecipe(new ItemStack(Block::stairCompactCobblestone, 4), { RecipeObject("#  "), RecipeObject("## "), RecipeObject("###"), RecipeObject('#', Block::cobblestone), });
    addRecipe(new ItemStack(Block::stairsBrick, 4), { RecipeObject("#  "), RecipeObject("## "), RecipeObject("###"), RecipeObject('#', Block::brick), });
    addRecipe(new ItemStack(Block::stairsStoneBrickSmooth, 4), { RecipeObject("#  "), RecipeObject("## "), RecipeObject("###"), RecipeObject('#', Block::stoneBrick), });
    addRecipe(new ItemStack(Block::stairsNetherBrick, 4), { RecipeObject("#  "), RecipeObject("## "), RecipeObject("###"), RecipeObject('#', Block::netherBrick), });
    addRecipe(new ItemStack(Block::stairsSandStone, 4), { RecipeObject("#  "), RecipeObject("## "), RecipeObject("###"), RecipeObject('#', Block::sandStone), });
    addRecipe(new ItemStack(Item::painting, 1), { RecipeObject("###"), RecipeObject("#X#"), RecipeObject("###"), RecipeObject('#', Item::stick), RecipeObject('X', Block::cloth), });
    addRecipe(new ItemStack(Item::appleGold, 1), { RecipeObject("###"), RecipeObject("#X#"), RecipeObject("###"), RecipeObject('#', Item::goldNugget), RecipeObject('X', Item::appleRed), });
    addRecipe(new ItemStack(Item::appleGold, 1), { RecipeObject("###"), RecipeObject("#X#"), RecipeObject("###"), RecipeObject('#', Block::blockGold), RecipeObject('X', Item::appleRed), }, true); // Beta 1.7.3: eight gold blocks around an apple, not gold nuggets.
    addRecipe(new ItemStack(Block::lever, 1), { RecipeObject("X"), RecipeObject("#"), RecipeObject('#', Block::cobblestone), RecipeObject('X', Item::stick), });
    addRecipe(new ItemStack(Block::torchRedstoneActive, 1), { RecipeObject("X"), RecipeObject("#"), RecipeObject('#', Item::stick), RecipeObject('X', Item::redstone), });
    addRecipe(new ItemStack(Item::redstoneRepeater, 1), { RecipeObject("#X#"), RecipeObject("III"), RecipeObject('#', Block::torchRedstoneActive), RecipeObject('X', Item::redstone), RecipeObject('I', Block::stone), });
    addRecipe(new ItemStack(Item::pocketSundial, 1), { RecipeObject(" # "), RecipeObject("#X#"), RecipeObject(" # "), RecipeObject('#', Item::ingotGold), RecipeObject('X', Item::redstone), });
    addRecipe(new ItemStack(Item::compass, 1), { RecipeObject(" # "), RecipeObject("#X#"), RecipeObject(" # "), RecipeObject('#', Item::ingotIron), RecipeObject('X', Item::redstone), });
    addRecipe(new ItemStack(Item::map, 1), { RecipeObject("###"), RecipeObject("#X#"), RecipeObject("###"), RecipeObject('#', Item::paper), RecipeObject('X', Item::compass), });
    addRecipe(new ItemStack(Block::button, 1), { RecipeObject("#"), RecipeObject("#"), RecipeObject('#', Block::stone), });
    addRecipe(new ItemStack(Block::pressurePlateStone, 1), { RecipeObject("##"), RecipeObject('#', Block::stone), });
    addRecipe(new ItemStack(Block::pressurePlatePlanks, 1), { RecipeObject("##"), RecipeObject('#', Block::planks), });
    addRecipe(new ItemStack(Block::dispenser, 1), { RecipeObject("###"), RecipeObject("#X#"), RecipeObject("#R#"), RecipeObject('#', Block::cobblestone), RecipeObject('X', Item::bow), RecipeObject('R', Item::redstone), });
    addRecipe(new ItemStack(Block::pistonBase, 1), { RecipeObject("TTT"), RecipeObject("#X#"), RecipeObject("#R#"), RecipeObject('#', Block::cobblestone), RecipeObject('X', Item::ingotIron), RecipeObject('R', Item::redstone), RecipeObject('T', Block::planks), });
    addRecipe(new ItemStack(Block::pistonStickyBase, 1), { RecipeObject("S"), RecipeObject("P"), RecipeObject('S', Item::slimeBall), RecipeObject('P', Block::pistonBase), });
    addRecipe(new ItemStack(Item::bed, 1), { RecipeObject("###"), RecipeObject("XXX"), RecipeObject('#', Block::cloth), RecipeObject('X', Block::planks), });
    addRecipe(new ItemStack(Block::enchantmentTable, 1), { RecipeObject(" B "), RecipeObject("D#D"), RecipeObject("###"), RecipeObject('#', Block::obsidian), RecipeObject('B', Item::book), RecipeObject('D', Item::diamond), });
    addShapelessRecipe(new ItemStack(Item::eyeOfEnder, 1), { RecipeObject(Item::enderPearl), RecipeObject(Item::blazePowder), });

    std::stable_sort(recipes.begin(), recipes.end(), RecipeSorter(*this));
    REV11_LOG_DEBUG("Recipes loaded: %zu\n", recipes.size());
}

void CraftingManager::addRecipe(ItemStack* itemstack, const std::vector<RecipeObject>& aobj, bool betaOnly)
{
    std::string s;
    std::size_t i = 0;
    int j = 0;
    int k = 0;
    if (!aobj.empty() && aobj[i].kind == RecipeObject::Kind::Rows)
    {
        for (const std::string& s2 : aobj[i].rows)
        {
            k++;
            j = static_cast<int>(s2.length());
            s += s2;
        }
        i++;
    }
    else
    {
        while (i < aobj.size() && aobj[i].kind == RecipeObject::Kind::Row)
        {
            const std::string& s1 = aobj[i].row;
            k++;
            j = static_cast<int>(s1.length());
            s += s1;
            i++;
        }
    }
    std::map<char, ItemStack*> hashmap;
    for (; i < aobj.size(); i++)
    {
        hashmap[aobj[i].symbol] = aobj[i].stack;
    }
    std::vector<ItemStack*> aitemstack(static_cast<std::size_t>(j * k), nullptr);
    for (std::size_t i1 = 0; i1 < aitemstack.size(); i1++)
    {
        const char c = s[i1];
        const std::map<char, ItemStack*>::iterator it = hashmap.find(c);
        if (it != hashmap.end())
        {
            aitemstack[i1] = it->second->copy();
        }
    }
    recipes.push_back(new ShapedRecipes(j, k, aitemstack, itemstack, betaOnly));
}

void CraftingManager::addShapelessRecipe(ItemStack* itemstack, const std::vector<RecipeObject>& aobj)
{
    std::vector<ItemStack*> arraylist;
    for (const RecipeObject& obj : aobj)
    {
        arraylist.push_back(obj.stack);
    }
    recipes.push_back(new ShapelessRecipes(itemstack, arraylist));
}

ItemStack* CraftingManager::findMatchingRecipe(InventoryCrafting& inventorycrafting)
{
    int i = 0;
    ItemStack* itemstack = nullptr;
    ItemStack* itemstack1 = nullptr;
    for (int j = 0; j < inventorycrafting.getSizeInventory(); j++)
    {
        ItemStack* itemstack2 = inventorycrafting.getStackInSlot(j);
        if (itemstack2 == nullptr)
        {
            continue;
        }
        if (i == 0)
        {
            itemstack = itemstack2;
        }
        if (i == 1)
        {
            itemstack1 = itemstack2;
        }
        i++;
    }
    if (!BetaContent::isCurrentWorldBeta() && !PocketContent::isCurrentWorldPocket() && i == 2 && itemstack->itemID == itemstack1->itemID && itemstack->stackSize == 1 && itemstack1->stackSize == 1 && Item::itemsList[static_cast<std::size_t>(itemstack->itemID)]->isDamageable())
    {
        Item* item = Item::itemsList[static_cast<std::size_t>(itemstack->itemID)];
        const int l = item->getMaxDamage() - itemstack->getItemDamageForDisplay();
        const int i1 = item->getMaxDamage() - itemstack1->getItemDamageForDisplay();
        const int j1 = l + i1 + (item->getMaxDamage() * 10) / 100;
        int k1 = item->getMaxDamage() - j1;
        if (k1 < 0)
        {
            k1 = 0;
        }
        return new ItemStack(itemstack->itemID, 1, k1);
    }
    for (std::size_t k = 0; k < recipes.size(); k++)
    {
        IRecipe* irecipe = recipes[k];
        if (irecipe->matches(inventorycrafting))
        {
            ItemStack* result = irecipe->getCraftingResult(inventorycrafting);
            if (BetaContent::isCurrentWorldBeta())
            {
                result->setItemDamage(BetaContent::normalizeMetadata(result->itemID, result->getItemDamage()));
                // Beta forbids food stacking.
                if (result->getMaxStackSize() == 1)
                {
                    result->stackSize = 1;
                }
            }
            else if (PocketContent::isCurrentWorldPocket())
            {
                result->setItemDamage(PocketContent::normalizeMetadata(result->itemID, result->getItemDamage()));
            }
            return result;
        }
    }
    return nullptr;
}

std::vector<IRecipe*>& CraftingManager::getRecipeList()
{
    return recipes;
}

} // namespace RevisionEngine
