#pragma once

namespace RevisionEngine
{

class IInventory;
class ItemStack;

class Slot
{
public:
    IInventory* inventory;
    int slotNumber;
    int xDisplayPosition;
    int yDisplayPosition;

    Slot(IInventory* iinventory, int i, int j, int k);

    virtual ~Slot() = default;

    virtual void onPickupFromSlot(ItemStack* itemstack);
    virtual bool isItemValid(ItemStack* itemstack);

    ItemStack* getStack();
    bool getHasStack();
    void putStack(ItemStack* itemstack);
    void onSlotChanged();
    virtual int getSlotStackLimit();
    virtual int getBackgroundIconIndex();
    virtual bool isEnabled();
    ItemStack* decrStackSize(int i);

private:
    int slotIndex;
};

} // namespace RevisionEngine
