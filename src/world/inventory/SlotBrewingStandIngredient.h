#pragma once

#include "world/inventory/Slot.h"

namespace RevisionEngine
{

class IInventory;
class ItemStack;

// Brewing slot that accepts only brewing ingredients.
class SlotBrewingStandIngredient : public Slot
{
public:
    SlotBrewingStandIngredient(IInventory* inventory, int index, int x, int y);

    bool isItemValid(ItemStack* itemstack) override;
    int getSlotStackLimit() override;
};

} // namespace RevisionEngine

