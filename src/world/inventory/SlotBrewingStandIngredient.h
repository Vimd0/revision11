#pragma once

#include "world/inventory/Slot.h"

namespace RevisionEngine
{

class IInventory;
class ItemStack;

class SlotBrewingStandIngredient : public Slot
{
public:
    SlotBrewingStandIngredient(IInventory* inventory, int index, int x, int y);

    bool isItemValid(ItemStack* itemstack) override;
    int getSlotStackLimit() override;
};

} // namespace RevisionEngine

