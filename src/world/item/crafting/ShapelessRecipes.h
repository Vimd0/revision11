#pragma once

#include "world/item/crafting/IRecipe.h"

#include <vector>

namespace RevisionEngine
{

class ItemStack;

// Shapeless recipe made from an unordered item list.
class ShapelessRecipes : public IRecipe
{
public:
    ShapelessRecipes(ItemStack* itemstack, std::vector<ItemStack*>& list);

    ItemStack* getRecipeOutput() const override;
    bool matches(InventoryCrafting& inventorycrafting) override;
    ItemStack* getCraftingResult(InventoryCrafting& inventorycrafting) override;
    int getRecipeSize() const override;
    bool isBetaCompatible() const override;
    bool isPocketCompatible() const override;

private:
    ItemStack* recipeOutput;
    std::vector<ItemStack*> recipeItems;
};

} // namespace RevisionEngine
