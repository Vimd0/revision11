#pragma once

#include <vector>

namespace RevisionEngine
{

class EntityPlayer;
class IInventory;
class InventoryPlayer;
class ItemStack;
class Slot;
class ICrafting;

// Base container: slots, click handling and transfer rules.
class Container
{
public:
    std::vector<ItemStack*> inventoryItemStacks;
    std::vector<Slot*> inventorySlots;
    int windowId;

    Container();
    virtual ~Container();

    virtual bool canInteractWith(EntityPlayer* entityplayer) = 0;

    void addSlot(Slot* slot);
    virtual void updateCraftingResults();
    virtual bool enchantItem(EntityPlayer* entityplayer, int i);
    Slot* getSlot(int i);
    virtual ItemStack* transferStackInSlot(int i);
    ItemStack* slotClick(int i, int j, bool flag, EntityPlayer* entityplayer);
    virtual void retrySlotClick(int i, int j, bool flag, EntityPlayer* entityplayer);
    virtual void onCraftGuiClosed(EntityPlayer* entityplayer);
    virtual void onCraftMatrixChanged(IInventory* iinventory);
    void putStackInSlot(int i, ItemStack* itemstack);
    void putStacksInSlots(std::vector<ItemStack*>& aitemstack);
    virtual void updateProgressBar(int i, int j);
    short func_20111_a(InventoryPlayer* inventoryplayer);
    virtual void func_20113_a(short word0);
    virtual void func_20110_b(short word0);

protected:
    bool mergeItemStack(ItemStack* itemstack, int i, int j, bool flag);
    std::vector<ICrafting*> crafters;

private:
    short field_20917_a;
};

} // namespace RevisionEngine
