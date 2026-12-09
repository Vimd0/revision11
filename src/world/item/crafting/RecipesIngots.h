#pragma once

namespace RevisionEngine
{

class CraftingManager;

// Registers ingot and storage block recipes.
class RecipesIngots
{
public:
    RecipesIngots();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
