#pragma once

namespace RevisionEngine
{

class CraftingManager;

class RecipesTools
{
public:
    RecipesTools();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
