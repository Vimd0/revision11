#pragma once

#include "world/inventory/Slot.h"

namespace RevisionEngine
{

class EntityPlayer;
class IInventory;
class ItemStack;

// Furnace output slot that awards experience on take.
class SlotFurnace : public Slot
{
public:
    SlotFurnace(EntityPlayer* player, IInventory* inventory, int index, int x, int y);

    bool isItemValid(ItemStack* itemstack) override;
    void onPickupFromSlot(ItemStack* itemstack) override;
    ItemStack* decrStackSize(int i) override;

protected:
    void onCrafting(ItemStack* itemstack, int i) override;
    void onCrafting(ItemStack* itemstack) override;

private:
    EntityPlayer* thePlayer;
    int field_75228_b;
};

} // namespace RevisionEngine

