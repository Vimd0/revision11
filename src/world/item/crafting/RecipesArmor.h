#pragma once

namespace RevisionEngine
{

class CraftingManager;

// Registers armor crafting recipes.
class RecipesArmor
{
public:
    RecipesArmor();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
