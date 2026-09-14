#pragma once
#include "inventory/Container.h"

namespace RevisionEngine
{

class IInventory;

class ContainerChest : public Container
{
public:
    ContainerChest(IInventory* iinventory, IInventory* iinventory1);

    bool canInteractWith(EntityPlayer* entityplayer) override;
    ItemStack* transferStackInSlot(int i) override;
    void onCraftGuiClosed(EntityPlayer* entityplayer) override;

private:
    IInventory* lowerChestInventory;
    int numRows;
};

} // namespace RevisionEngine
