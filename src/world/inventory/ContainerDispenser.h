#pragma once
#include "world/inventory/Container.h"

namespace RevisionEngine
{

class TileEntityDispenser;

// Dispenser and dropper container with nine slots.
class ContainerDispenser : public Container
{
public:
    ContainerDispenser(IInventory* iinventory, TileEntityDispenser* tileentitydispenser);

    bool canInteractWith(EntityPlayer* entityplayer) override;
    ItemStack* transferStackInSlot(int i) override;

private:
    TileEntityDispenser* tileEntityDispenser;
};

} // namespace RevisionEngine
