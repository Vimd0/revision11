#include "world/item/crafting/RecipesWeapons.h"

#include "world/level/block/Block.h"
#include "world/item/crafting/CraftingManager.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/item/crafting/RecipeObject.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

RecipesWeapons::RecipesWeapons() = default;

void RecipesWeapons::addRecipes(CraftingManager& craftingmanager)
{
    static const std::vector<std::string> recipePatterns[] = {{ "X", "X", "#" }, };
    const std::vector<ItemStack*> materials = { new ItemStack(Block::planks, 1, -1), new ItemStack(Block::cobblestone, 1, -1), new ItemStack(Item::ingotIron), new ItemStack(Item::diamond), new ItemStack(Item::ingotGold), };
    const std::vector<std::vector<Item*>> items = {{ Item::swordWood, Item::swordStone, Item::swordSteel, Item::swordDiamond, Item::swordGold }, };
    for (int i = 0; i < static_cast<int>(materials.size()); i++)
    {
        ItemStack* obj = materials[static_cast<std::size_t>(i)]; for (int j = 0; j < static_cast<int>(items.size()); j++) {Item* item = items[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)]; craftingmanager.addRecipe(new ItemStack(item), { RecipeObject(recipePatterns[j]), RecipeObject('#', Item::stick), RecipeObject('X', obj), }); }
    }
    craftingmanager.addRecipe(new ItemStack(Item::bow, 1), { RecipeObject(" #X"), RecipeObject("# X"), RecipeObject(" #X"), RecipeObject('X', Item::silk), RecipeObject('#', Item::stick), });
    craftingmanager.addRecipe(new ItemStack(Item::arrow, 4), { RecipeObject("X"), RecipeObject("#"), RecipeObject("Y"), RecipeObject('Y', Item::feather), RecipeObject('X', Item::flint), RecipeObject('#', Item::stick), });
}

} // namespace RevisionEngine
