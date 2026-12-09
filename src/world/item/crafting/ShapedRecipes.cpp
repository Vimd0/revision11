#include "world/item/crafting/ShapedRecipes.h"

#include "world/inventory/InventoryCrafting.h"
#include "world/item/ItemStack.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

#include <cstddef>

namespace RevisionEngine
{

ShapedRecipes::ShapedRecipes(int i, int j, const std::vector<ItemStack*>& aitemstack, ItemStack* itemstack, bool betaOnly) : recipeOutputItemID(itemstack->itemID), recipeWidth(i), recipeHeight(j), recipeItems(aitemstack), recipeOutput(itemstack), betaOnly(betaOnly)
{
}

ItemStack* ShapedRecipes::getRecipeOutput() const
{
    return recipeOutput;
}

bool ShapedRecipes::matches(InventoryCrafting& inventorycrafting)
{
    // Marks recipes that exist only in the Beta 1.7.3 or Pocket Edition 0.7.6 alpha.
    if (betaOnly && !BetaContent::isCurrentWorldBeta())
    {
        return false;
    }
    if (BetaContent::isCurrentWorldBeta() && !isBetaCompatible())
    {
        return false;
    }
    if (PocketContent::isCurrentWorldPocket() && !isPocketCompatible())
    {
        return false;
    }
    for (int i = 0; i <= 3 - recipeWidth; i++)
    {
        for (int j = 0; j <= 3 - recipeHeight; j++)
        {
            if (func_21137_a(inventorycrafting, i, j, true))
            {
                return true;
            }
            if (func_21137_a(inventorycrafting, i, j, false))
            {
                return true;
            }
        }
    }
    return false;
}

bool ShapedRecipes::func_21137_a(InventoryCrafting& inventorycrafting, int i, int j, bool flag)
{
    for (int k = 0; k < 3; k++)
    {
        for (int l = 0; l < 3; l++)
        {
            const int i1 = k - i;
            const int j1 = l - j;
            ItemStack* itemstack = nullptr;
            if (i1 >= 0 && j1 >= 0 && i1 < recipeWidth && j1 < recipeHeight)
            {
                if (flag)
                {
                    itemstack = recipeItems[static_cast<std::size_t>((recipeWidth - i1 - 1) + j1 * recipeWidth)];
                }
                else
                {
                    itemstack = recipeItems[static_cast<std::size_t>(i1 + j1 * recipeWidth)];
                }
            }
            ItemStack* itemstack1 = inventorycrafting.getStackInRowAndColumn(k, l);
            if (itemstack1 == nullptr && itemstack == nullptr)
            {
                continue;
            }
            if ((itemstack1 == nullptr && itemstack != nullptr) || (itemstack1 != nullptr && itemstack == nullptr))
            {
                return false;
            }
            if (itemstack->itemID != itemstack1->itemID)
            {
                return false;
            }
            if (itemstack->getItemDamage() != -1 && itemstack->getItemDamage() != itemstack1->getItemDamage())
            {
                return false;
            }
        }
    }
    return true;
}

ItemStack* ShapedRecipes::getCraftingResult(InventoryCrafting& inventorycrafting)
{
    (void)inventorycrafting;
    return new ItemStack(recipeOutput->itemID, recipeOutput->stackSize, recipeOutput->getItemDamage());
}

int ShapedRecipes::getRecipeSize() const
{
    return recipeWidth * recipeHeight;
}

bool ShapedRecipes::isBetaCompatible() const
{
    if (!BetaContent::isAllowedStack(recipeOutput))
    {
        return false;
    }
    for (ItemStack* ingredient : recipeItems)
    {
        if (ingredient != nullptr && !BetaContent::isAllowedStack(ingredient))
        {
            return false;
        }
    }
    return true;
}

bool ShapedRecipes::isPocketCompatible() const
{
    if (!PocketContent::isAllowedStack(recipeOutput))
    {
        return false;
    }
    for (ItemStack* ingredient : recipeItems)
    {
        if (ingredient != nullptr && !PocketContent::isAllowedStack(ingredient))
        {
            return false;
        }
    }
    return true;
}

} // namespace RevisionEngine
