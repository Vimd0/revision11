#include "inventory/RecipeSorter.h"

#include "inventory/CraftingManager.h"
#include "inventory/IRecipe.h"
#include "inventory/ShapedRecipes.h"
#include "inventory/ShapelessRecipes.h"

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
