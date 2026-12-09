#pragma once

namespace RevisionEngine
{

class IInventory;
class ItemStack;

// One container slot: position, inventory index and click rules.
class Slot
{
public:
    IInventory* inventory;
    int slotNumber;
    int xDisplayPosition;
    int yDisplayPosition;
    int getSlotIndex() const { return slotIndex; }

    Slot(IInventory* iinventory, int i, int j, int k);

    virtual ~Slot() = default;

    virtual void onPickupFromSlot(ItemStack* itemstack);
    virtual bool isItemValid(ItemStack* itemstack);

    ItemStack* getStack();
    bool getHasStack();
    void putStack(ItemStack* itemstack);
    void onSlotChanged();
    void onSlotChange(ItemStack* itemstack, ItemStack* itemstack1);
    virtual int getSlotStackLimit();
    virtual int getBackgroundIconIndex();
    virtual bool isEnabled();
    virtual ItemStack* decrStackSize(int i);

protected:
    virtual void onCrafting(ItemStack* itemstack, int i);
    virtual void onCrafting(ItemStack* itemstack);

private:
    int slotIndex;
};

} // namespace RevisionEngine
