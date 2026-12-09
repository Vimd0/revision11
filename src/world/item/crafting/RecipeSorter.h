#pragma once

namespace RevisionEngine
{

class CraftingManager;
class IRecipe;

// Comparator that orders recipes by size and type.
class RecipeSorter
{
public:
    explicit RecipeSorter(CraftingManager& craftingmanager);

    bool operator()(const IRecipe* irecipe, const IRecipe* irecipe1) const;

private:
    CraftingManager& craftingManager;
};

} // namespace RevisionEngine
