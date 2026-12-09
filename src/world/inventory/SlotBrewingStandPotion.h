#pragma once

#include "world/inventory/Slot.h"

namespace RevisionEngine
{

class EntityPlayer;
class IInventory;
class ItemStack;

// Brewing slot that accepts bottles and potions.
class SlotBrewingStandPotion : public Slot
{
public:
    SlotBrewingStandPotion(EntityPlayer* player, IInventory* inventory, int index, int x, int y);

    static bool canHoldPotion(ItemStack* itemstack);

    bool isItemValid(ItemStack* itemstack) override;
    int getSlotStackLimit() override;
    void onPickupFromSlot(ItemStack* itemstack) override;

private:
    EntityPlayer* thePlayer;
};

} // namespace RevisionEngine

