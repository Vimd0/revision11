#pragma once

namespace RevisionEngine
{

class CraftingManager;

// Registers weapon and arrow recipes.
class RecipesWeapons
{
public:
    RecipesWeapons();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
