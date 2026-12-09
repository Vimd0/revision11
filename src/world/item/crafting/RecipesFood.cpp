#include "world/item/crafting/RecipesFood.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFlower.h"
#include "world/item/crafting/CraftingManager.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/item/crafting/RecipeObject.h"

namespace RevisionEngine
{

RecipesFood::RecipesFood() = default;

void RecipesFood::addRecipes(CraftingManager& craftingmanager)
{
    craftingmanager.addShapelessRecipe(new ItemStack(Item::bowlSoup), { RecipeObject(Block::mushroomBrown), RecipeObject(Block::mushroomRed), RecipeObject(Item::bowlEmpty), });
    craftingmanager.addRecipe(new ItemStack(Item::cookie, 8), { RecipeObject("#X#"), RecipeObject('X', new ItemStack(Item::dyePowder, 1, 3)), RecipeObject('#', Item::wheat), });
    craftingmanager.addRecipe(new ItemStack(Block::melon), { RecipeObject("MMM"), RecipeObject("MMM"), RecipeObject("MMM"), RecipeObject('M', Item::melon), });
    craftingmanager.addRecipe(new ItemStack(Item::melonSeeds), { RecipeObject("M"), RecipeObject('M', Item::melon), });
    craftingmanager.addRecipe(new ItemStack(Item::pumpkinSeeds, 4), { RecipeObject("M"), RecipeObject('M', Block::pumpkin), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::fermentedSpiderEye), { RecipeObject(Item::spiderEye), RecipeObject(Block::mushroomBrown), RecipeObject(Item::sugar), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::speckledMelon), { RecipeObject(Item::melon), RecipeObject(Item::goldNugget), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::blazePowder, 2), { RecipeObject(Item::blazeRod), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::magmaCream), { RecipeObject(Item::blazePowder), RecipeObject(Item::slimeBall), });
}

} // namespace RevisionEngine
