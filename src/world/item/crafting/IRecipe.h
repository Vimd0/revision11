#pragma once

namespace RevisionEngine
{

class InventoryCrafting;
class ItemStack;

// Interface for a crafting recipe.
class IRecipe
{
public:
    virtual ~IRecipe() = default;

    virtual bool matches(InventoryCrafting& inventorycrafting) = 0;
    virtual ItemStack* getCraftingResult(InventoryCrafting& inventorycrafting) = 0;
    virtual int getRecipeSize() const = 0;
    virtual ItemStack* getRecipeOutput() const = 0;
    virtual bool isBetaCompatible() const { return true; }
    virtual bool isPocketCompatible() const { return true; }
};

} // namespace RevisionEngine
