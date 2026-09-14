#pragma once

#include "inventory/IRecipe.h"

#include <vector>

namespace RevisionEngine
{

class ItemStack;

class ShapedRecipes : public IRecipe
{
public:
    const int recipeOutputItemID;

    ShapedRecipes(int i, int j, const std::vector<ItemStack*>& aitemstack, ItemStack* itemstack);

    ItemStack* getRecipeOutput() const override;
    bool matches(InventoryCrafting& inventorycrafting) override;
    ItemStack* getCraftingResult(InventoryCrafting& inventorycrafting) override;
    int getRecipeSize() const override;

private:
    bool func_21137_a(InventoryCrafting& inventorycrafting, int i, int j, bool flag);

    int recipeWidth;
    int recipeHeight;
    std::vector<ItemStack*> recipeItems;
    ItemStack* recipeOutput;
};

} // namespace RevisionEngine
