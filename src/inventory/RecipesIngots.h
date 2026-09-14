#pragma once

namespace RevisionEngine
{

class CraftingManager;

class RecipesIngots
{
public:
    RecipesIngots();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
