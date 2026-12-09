#pragma once

#include "world/item/crafting/IRecipe.h"

#include <vector>

namespace RevisionEngine
{

class ItemStack;

// Shaped recipe with a fixed pattern and ingredient map.
class ShapedRecipes : public IRecipe
{
public:
    const int recipeOutputItemID;

    ShapedRecipes(int i, int j, const std::vector<ItemStack*>& aitemstack, ItemStack* itemstack, bool betaOnly = false);

    ItemStack* getRecipeOutput() const override;
    bool matches(InventoryCrafting& inventorycrafting) override;
    ItemStack* getCraftingResult(InventoryCrafting& inventorycrafting) override;
    int getRecipeSize() const override;
    bool isBetaCompatible() const override;
    bool isPocketCompatible() const override;

private:
    bool func_21137_a(InventoryCrafting& inventorycrafting, int i, int j, bool flag);

    int recipeWidth;
    int recipeHeight;
    std::vector<ItemStack*> recipeItems;
    ItemStack* recipeOutput;
    bool betaOnly;
};

} // namespace RevisionEngine
