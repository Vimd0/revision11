#include "world/item/crafting/RecipesTools.h"

#include "world/level/block/Block.h"
#include "world/item/crafting/CraftingManager.h"
#include "world/item/Item.h"
#include "world/item/ItemShears.h"
#include "world/item/ItemStack.h"
#include "world/item/crafting/RecipeObject.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

RecipesTools::RecipesTools() = default;

void RecipesTools::addRecipes(CraftingManager& craftingmanager)
{
    static const std::vector<std::string> recipePatterns[] = {{ "XXX", " # ", " # " }, { "X", "#", "#" }, { "XX", "X#", " #" }, { "XX", " #", " #" }, };
    const std::vector<ItemStack*> materials = { new ItemStack(Block::planks, 1, -1), new ItemStack(Block::cobblestone, 1, -1), new ItemStack(Item::ingotIron), new ItemStack(Item::diamond), new ItemStack(Item::ingotGold), };
    const std::vector<std::vector<Item*>> items = {{ Item::pickaxeWood, Item::pickaxeStone, Item::pickaxeSteel, Item::pickaxeDiamond, Item::pickaxeGold }, { Item::shovelWood, Item::shovelStone, Item::shovelSteel, Item::shovelDiamond, Item::shovelGold }, { Item::axeWood, Item::axeStone, Item::axeSteel, Item::axeDiamond, Item::axeGold }, { Item::hoeWood, Item::hoeStone, Item::hoeSteel, Item::hoeDiamond, Item::hoeGold }, };
    for (int i = 0; i < static_cast<int>(materials.size()); i++)
    {
        ItemStack* obj = materials[static_cast<std::size_t>(i)]; for (int j = 0; j < static_cast<int>(items.size()); j++) {Item* item = items[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)];     craftingmanager.addRecipe(new ItemStack(item), { RecipeObject(recipePatterns[j]), RecipeObject('#', Item::stick), RecipeObject('X', obj), }); }
    }
    craftingmanager.addRecipe(new ItemStack(Item::shears), { RecipeObject(" #"), RecipeObject("# "), RecipeObject('#', Item::ingotIron), });
}

} // namespace RevisionEngine
