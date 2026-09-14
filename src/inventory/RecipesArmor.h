#pragma once

namespace RevisionEngine
{

class CraftingManager;

class RecipesArmor
{
public:
    RecipesArmor();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
