#pragma once
#include "world/inventory/Container.h"

namespace RevisionEngine
{

class TileEntityBrewingStand;

// Brewing stand container with potion and ingredient slots.
class ContainerBrewingStand : public Container
{
public:
    ContainerBrewingStand(InventoryPlayer* inventoryplayer, TileEntityBrewingStand* tileentitybrewingstand);

    void updateCraftingResults() override;
    void updateProgressBar(int i, int j) override;
    bool canInteractWith(EntityPlayer* entityplayer) override;
    ItemStack* transferStackInSlot(int i) override;

private:
    TileEntityBrewingStand* tileBrewingStand;
    int brewTime;
};

} // namespace RevisionEngine
