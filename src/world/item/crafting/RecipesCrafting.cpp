#include "world/item/crafting/RecipesCrafting.h"

#include "world/level/block/Block.h"
#include "world/item/crafting/CraftingManager.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/item/crafting/RecipeObject.h"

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
    craftingmanager.addRecipe(new ItemStack(Block::netherBrick, 1), { RecipeObject("NN"), RecipeObject("NN"), RecipeObject('N', Item::netherrackBrick), });
    craftingmanager.addRecipe(new ItemStack(Item::itemFrame, 1), { RecipeObject("###"), RecipeObject("#X#"), RecipeObject("###"), RecipeObject('#', Item::stick), RecipeObject('X', Item::leather), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::fireballCharge, 3), { RecipeObject(Item::gunpowder), RecipeObject(Item::blazePowder), RecipeObject(Item::coal), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::fireballCharge, 3), { RecipeObject(Item::gunpowder), RecipeObject(Item::blazePowder), RecipeObject(new ItemStack(Item::coal, 1, 1)), });
    craftingmanager.addRecipe(new ItemStack(Block::netherReactor), { RecipeObject("IDI"), RecipeObject("IDI"), RecipeObject("IDI"), RecipeObject('I', Item::ingotIron), RecipeObject('D', Item::diamond) });
    craftingmanager.addRecipe(new ItemStack(Block::stonecutterBench), { RecipeObject("##"), RecipeObject("##"), RecipeObject('#', Block::cobblestone) });

    // Custom Recipes
    craftingmanager.addRecipe(new ItemStack(Item::quiver, 1), { RecipeObject("X##"), RecipeObject("X##"), RecipeObject("X##"), RecipeObject('X', Item::silk), RecipeObject('#', Item::leather) });
}

} // namespace RevisionEngine
