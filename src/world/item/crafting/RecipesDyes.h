#pragma once

namespace RevisionEngine
{

class CraftingManager;

// Registers dye recipes for wool and colored items.
class RecipesDyes
{
public:
    RecipesDyes();

    void addRecipes(CraftingManager& craftingmanager);
};

} // namespace RevisionEngine
