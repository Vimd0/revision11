#pragma once
#include "world/inventory/Container.h"

namespace RevisionEngine
{

class TileEntityFurnace;

// Furnace container with input, fuel and output slots.
class ContainerFurnace : public Container
{
public:
    ContainerFurnace(InventoryPlayer* inventoryplayer, TileEntityFurnace* tileentityfurnace);

    void updateCraftingResults() override;
    void updateProgressBar(int i, int j) override;
    bool canInteractWith(EntityPlayer* entityplayer) override;
    ItemStack* transferStackInSlot(int i) override;

private:
    TileEntityFurnace* furnace;
    int lastCookTime;
    int lastBurnTime;
    int lastItemBurnTime;
};

} // namespace RevisionEngine
