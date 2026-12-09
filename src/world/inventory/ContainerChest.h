#pragma once
#include "world/inventory/Container.h"

namespace RevisionEngine
{

class IInventory;

// Chest container that maps chest slots to the inventory.
class ContainerChest : public Container
{
public:
    ContainerChest(IInventory* iinventory, IInventory* iinventory1);
    ~ContainerChest() override;

    bool canInteractWith(EntityPlayer* entityplayer) override;
    ItemStack* transferStackInSlot(int i) override;
    void onCraftGuiClosed(EntityPlayer* entityplayer) override;

private:
    IInventory* lowerChestInventory;
    int numRows;
    bool chestClosed;
};

} // namespace RevisionEngine
