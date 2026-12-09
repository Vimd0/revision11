#pragma once

#include "world/inventory/Slot.h"

namespace RevisionEngine
{

class EntityPlayer;
class InventoryCrafting;
class IInventory;

// Crafting output slot that consumes grid items on take.
class SlotCrafting : public Slot
{
public:
    SlotCrafting(EntityPlayer* entityplayer, InventoryCrafting* craftMatrix, IInventory* craftResult, int i, int j, int k);

    bool isItemValid(ItemStack* itemstack) override;
    void onPickupFromSlot(ItemStack* itemstack) override;

private:
    EntityPlayer* thePlayer;
    InventoryCrafting* craftMatrix;
    int amountCrafted;
};

} // namespace RevisionEngine

