#include "world/item/crafting/RecipeSorter.h"

#include "world/item/crafting/CraftingManager.h"
#include "world/item/crafting/IRecipe.h"
#include "world/item/crafting/ShapedRecipes.h"
#include "world/item/crafting/ShapelessRecipes.h"

namespace RevisionEngine
{

RecipeSorter::RecipeSorter(CraftingManager& craftingmanager) : craftingManager(craftingmanager)
{
}

bool RecipeSorter::operator()(const IRecipe* irecipe, const IRecipe* irecipe1) const
{
    if (dynamic_cast<const ShapelessRecipes*>(irecipe) != nullptr && dynamic_cast<const ShapedRecipes*>(irecipe1) != nullptr)
    {
        return false;
    }
    if (dynamic_cast<const ShapelessRecipes*>(irecipe1) != nullptr && dynamic_cast<const ShapedRecipes*>(irecipe) != nullptr)
    {
        return true;
    }
    if (irecipe1->getRecipeSize() < irecipe->getRecipeSize())
    {
        return true;
    }
    return false;
}

} // namespace RevisionEngine
