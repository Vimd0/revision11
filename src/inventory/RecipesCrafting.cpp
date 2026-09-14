#include "inventory/RecipesCrafting.h"

#include "block/Block.h"
#include "inventory/CraftingManager.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "inventory/RecipeObject.h"

namespace RevisionEngine
{

RecipesCrafting::RecipesCrafting() = default;

void RecipesCrafting::addRecipes(CraftingManager& craftingmanager)
{
    craftingmanager.addRecipe(new ItemStack(Block::chest), { RecipeObject("###"), RecipeObject("# #"), RecipeObject("###"), RecipeObject('#', Block::planks), });
    craftingmanager.addRecipe(new ItemStack(Block::stoneOvenIdle), { RecipeObject("###"), RecipeObject("# #"), RecipeObject("###"), RecipeObject('#', Block::cobblestone), });
    craftingmanager.addRecipe(new ItemStack(Block::workbench), { RecipeObject("##"), RecipeObject("##"), RecipeObject('#', Block::planks), });
    craftingmanager.addRecipe(new ItemStack(Block::sandStone), { RecipeObject("##"), RecipeObject("##"), RecipeObject('#', Block::sand), });
    craftingmanager.addRecipe(new ItemStack(Block::stoneBrick, 4), { RecipeObject("##"), RecipeObject("##"), RecipeObject('#', Block::stone), });
    craftingmanager.addRecipe(new ItemStack(Block::fenceIron, 16), { RecipeObject("###"), RecipeObject("###"), RecipeObject('#', Item::ingotIron), });
    craftingmanager.addRecipe(new ItemStack(Block::thinGlass, 16), { RecipeObject("###"), RecipeObject("###"), RecipeObject('#', Block::glass), });
}

} // namespace RevisionEngine
