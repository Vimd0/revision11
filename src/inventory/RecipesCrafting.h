#pragma once

namespace RevisionEngine
{

class CraftingManager;

class RecipesCrafting
{
public:
    RecipesCrafting();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
