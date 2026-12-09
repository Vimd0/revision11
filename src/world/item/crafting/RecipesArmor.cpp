#include "world/item/crafting/RecipesArmor.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/item/crafting/CraftingManager.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/item/crafting/RecipeObject.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

RecipesArmor::RecipesArmor() = default;

void RecipesArmor::addRecipes(CraftingManager& craftingmanager)
{
    static const std::vector<std::string> recipePatterns[] = {
        { "XXX", "X X" },
        { "X X", "XXX", "XXX" },
        { "XXX", "X X", "X X" },
        { "X X", "X X" },
    };
    const std::vector<ItemStack*> materials = {
        new ItemStack(Item::leather),
        new ItemStack(Block::fire, 1, -1),
        new ItemStack(Item::ingotIron),
        new ItemStack(Item::diamond),
        new ItemStack(Item::ingotGold),
    };
    const std::vector<std::vector<Item*>> items = {
        { Item::helmetLeather, Item::helmetChain, Item::helmetSteel, Item::helmetDiamond, Item::helmetGold },
        { Item::plateLeather, Item::plateChain, Item::plateSteel, Item::plateDiamond, Item::plateGold },
        { Item::legsLeather, Item::legsChain, Item::legsSteel, Item::legsDiamond, Item::legsGold },
        { Item::bootsLeather, Item::bootsChain, Item::bootsSteel, Item::bootsDiamond, Item::bootsGold },
    };
    for (int i = 0; i < static_cast<int>(materials.size()); i++)
    {
        ItemStack* obj = materials[static_cast<std::size_t>(i)];
        for (int j = 0; j < static_cast<int>(items.size()); j++)
        {
            Item* item = items[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)];
            craftingmanager.addRecipe(new ItemStack(item), {
                RecipeObject(recipePatterns[j]),
                RecipeObject('X', obj),
            });
        }
    }
}

} // namespace RevisionEngine
