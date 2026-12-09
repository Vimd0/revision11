#include "world/item/crafting/ShapelessRecipes.h"

#include "world/inventory/InventoryCrafting.h"
#include "world/item/ItemStack.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"

#include <cstddef>

namespace RevisionEngine
{

ShapelessRecipes::ShapelessRecipes(ItemStack* itemstack, std::vector<ItemStack*>& list) : recipeOutput(itemstack), recipeItems(list)
{
}

ItemStack* ShapelessRecipes::getRecipeOutput() const
{
    return recipeOutput;
}

bool ShapelessRecipes::matches(InventoryCrafting& inventorycrafting)
{
    if (BetaContent::isCurrentWorldBeta() && !isBetaCompatible())
    {
        return false;
    }
    if (PocketContent::isCurrentWorldPocket() && !isPocketCompatible())
    {
        return false;
    }
    std::vector<ItemStack*> arraylist(recipeItems);
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            ItemStack* itemstack = inventorycrafting.getStackInRowAndColumn(j, i);
            if (itemstack == nullptr)
            {
                continue;
            }
            bool flag = false;
            for (std::size_t k = 0; k < arraylist.size(); k++)
            {
                ItemStack* itemstack1 = arraylist[k];
                if (itemstack->itemID != itemstack1->itemID || (itemstack1->getItemDamage() != -1 && itemstack->getItemDamage() != itemstack1->getItemDamage()))
                {
                    continue;
                }
                flag = true;
                arraylist.erase(arraylist.begin() + static_cast<std::ptrdiff_t>(k));
                break;
            }
            if (!flag)
            {
                return false;
            }
        }
    }
    return arraylist.empty();
}

ItemStack* ShapelessRecipes::getCraftingResult(InventoryCrafting& inventorycrafting)
{
    (void)inventorycrafting;
    return recipeOutput->copy();
}

int ShapelessRecipes::getRecipeSize() const
{
    return static_cast<int>(recipeItems.size());
}

bool ShapelessRecipes::isBetaCompatible() const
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

bool ShapelessRecipes::isPocketCompatible() const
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
