#include "world/item/crafting/RecipesDyes.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockCloth.h"
#include "world/level/block/BlockFlower.h"
#include "world/item/crafting/CraftingManager.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/item/crafting/RecipeObject.h"

namespace RevisionEngine
{

RecipesDyes::RecipesDyes() = default;

void RecipesDyes::addRecipes(CraftingManager& craftingmanager)
{
    for (int i = 0; i < 16; i++)
    {
        craftingmanager.addShapelessRecipe(new ItemStack(Block::cloth, 1, BlockCloth::getDyeFromBlock(i)), { RecipeObject(new ItemStack(Item::dyePowder, 1, i)), RecipeObject(new ItemStack(Item::itemsList[static_cast<std::size_t>(Block::cloth->blockID)], 1, 0)), });
    }
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 2, 11), { RecipeObject(Block::plantYellow), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 2, 1), { RecipeObject(Block::plantRed) });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 3, 15), { RecipeObject(Item::bone), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 2, 9), { RecipeObject(new ItemStack(Item::dyePowder, 1, 1)), RecipeObject(new ItemStack(Item::dyePowder, 1, 15)), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 2, 14), { RecipeObject(new ItemStack(Item::dyePowder, 1, 1)), RecipeObject(new ItemStack(Item::dyePowder, 1, 11)), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 2, 10), { RecipeObject(new ItemStack(Item::dyePowder, 1, 2)), RecipeObject(new ItemStack(Item::dyePowder, 1, 15)), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 2, 8), { RecipeObject(new ItemStack(Item::dyePowder, 1, 0)), RecipeObject(new ItemStack(Item::dyePowder, 1, 15)), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 2, 7), { RecipeObject(new ItemStack(Item::dyePowder, 1, 8)), RecipeObject(new ItemStack(Item::dyePowder, 1, 15)), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 3, 7), { RecipeObject(new ItemStack(Item::dyePowder, 1, 0)), RecipeObject(new ItemStack(Item::dyePowder, 1, 15)), RecipeObject(new ItemStack(Item::dyePowder, 1, 15)), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 2, 12), { RecipeObject(new ItemStack(Item::dyePowder, 1, 4)), RecipeObject(new ItemStack(Item::dyePowder, 1, 15)), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 2, 6), { RecipeObject(new ItemStack(Item::dyePowder, 1, 4)), RecipeObject(new ItemStack(Item::dyePowder, 1, 2)), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 2, 5), { RecipeObject(new ItemStack(Item::dyePowder, 1, 4)), RecipeObject(new ItemStack(Item::dyePowder, 1, 1)), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 2, 13), { RecipeObject(new ItemStack(Item::dyePowder, 1, 5)), RecipeObject(new ItemStack(Item::dyePowder, 1, 9)), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 3, 13), { RecipeObject(new ItemStack(Item::dyePowder, 1, 4)), RecipeObject(new ItemStack(Item::dyePowder, 1, 1)), RecipeObject(new ItemStack(Item::dyePowder, 1, 9)), });
    craftingmanager.addShapelessRecipe(new ItemStack(Item::dyePowder, 4, 13), { RecipeObject(new ItemStack(Item::dyePowder, 1, 4)), RecipeObject(new ItemStack(Item::dyePowder, 1, 1)), RecipeObject(new ItemStack(Item::dyePowder, 1, 1)), RecipeObject(new ItemStack(Item::dyePowder, 1, 15)), });
}

} // namespace RevisionEngine
