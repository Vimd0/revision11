#pragma once

namespace RevisionEngine
{

class CraftingManager;

// Registers food recipes such as bread, cake and stew.
class RecipesFood
{
public:
    RecipesFood();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
