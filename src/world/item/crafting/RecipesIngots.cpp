#include "world/item/crafting/RecipesIngots.h"

#include "world/level/block/Block.h"
#include "world/item/crafting/CraftingManager.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/item/crafting/RecipeObject.h"

#include <string>
#include <utility>
#include <vector>

namespace RevisionEngine
{

RecipesIngots::RecipesIngots() = default;

void RecipesIngots::addRecipes(CraftingManager& craftingmanager)
{
    const std::vector<std::pair<Block*, ItemStack*>> recipeItems = {{ Block::blockGold, new ItemStack(Item::ingotGold, 9) }, { Block::blockSteel, new ItemStack(Item::ingotIron, 9) }, { Block::blockDiamond, new ItemStack(Item::diamond, 9) }, { Block::blockLapis, new ItemStack(Item::dyePowder, 9, 4) }, };
    for (const std::pair<Block*, ItemStack*>& entry : recipeItems)
    {
        Block* block = entry.first; ItemStack* itemstack = entry.second; craftingmanager.addRecipe(new ItemStack(block), { RecipeObject("###"), RecipeObject("###"), RecipeObject("###"), RecipeObject('#', itemstack), }); craftingmanager.addRecipe(itemstack, { RecipeObject("#"), RecipeObject('#', block), });
    }
    craftingmanager.addRecipe(new ItemStack(Item::ingotGold), { RecipeObject("###"), RecipeObject("###"), RecipeObject("###"), RecipeObject('#', Item::goldNugget), });
    craftingmanager.addRecipe(new ItemStack(Item::goldNugget, 9), { RecipeObject("#"), RecipeObject('#', Item::ingotGold), });
}

} // namespace RevisionEngine
