#pragma once

namespace RevisionEngine
{

class CraftingManager;

// Registers tool recipes.
class RecipesTools
{
public:
    RecipesTools();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
