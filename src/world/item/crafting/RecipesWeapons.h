#pragma once

namespace RevisionEngine
{

class CraftingManager;

class RecipesWeapons
{
public:
    RecipesWeapons();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
