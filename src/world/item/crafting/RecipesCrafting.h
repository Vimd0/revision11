#pragma once

namespace RevisionEngine
{

class CraftingManager;

// Registers general crafting recipes for tools and blocks.
class RecipesCrafting
{
public:
    RecipesCrafting();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
