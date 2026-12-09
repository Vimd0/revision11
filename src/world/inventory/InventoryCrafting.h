#pragma once

#include "world/inventory/IInventory.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class Container;
class ItemStack;

// Crafting grid inventory with a size and change handler.
class InventoryCrafting : public IInventory
{
public:
    InventoryCrafting(Container* container, int i, int j);

    int getSizeInventory() override;
    ItemStack* getStackInSlot(int i) override;
    ItemStack* getStackInRowAndColumn(int i, int j);
    std::string getInvName() override;
    ItemStack* decrStackSize(int i, int j) override;
    void setInventorySlotContents(int i, ItemStack* itemstack) override;
    int getInventoryStackLimit() override;
    void onInventoryChanged() override;
    bool isUseableByPlayer(EntityPlayer* entityplayer) override;
    void openChest() override;
    void closeChest() override;

private:
    std::vector<ItemStack*> stackList;
    Container* eventHandler;
    int inventoryWidth;
};

} // namespace RevisionEngine
