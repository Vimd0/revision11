#pragma once

#include "world/item/crafting/RecipeObject.h"

#include <vector>

namespace RevisionEngine
{

class IRecipe;
class InventoryCrafting;
class ItemStack;

// Recipe registry with shaped and shapeless lookup.
class CraftingManager
{
public:
    static CraftingManager* getInstance();

    void addRecipe(ItemStack* itemstack, const std::vector<RecipeObject>& aobj, bool betaOnly = false);
    void addShapelessRecipe(ItemStack* itemstack, const std::vector<RecipeObject>& aobj);
    ItemStack* findMatchingRecipe(InventoryCrafting& inventorycrafting);
    std::vector<IRecipe*>& getRecipeList();

private:
    CraftingManager();

    std::vector<IRecipe*> recipes;
};

} // namespace RevisionEngine
