#pragma once

#include "world/inventory/Container.h"

namespace RevisionEngine
{

class EntityPlayer;
class InventoryCrafting;
class InventoryCraftResult;
class InventoryPlayer;

// Player inventory container with armor and a 2x2 grid.
class ContainerPlayer : public Container
{
public:
    InventoryCrafting* craftMatrix;
    InventoryCraftResult* craftResult;
    EntityPlayer* entityPlayer;
    int craftTick;

    ContainerPlayer(InventoryPlayer* inventoryplayer, bool flag);
    ~ContainerPlayer() override;

    bool canInteractWith(EntityPlayer* entityplayer) override;
    void onCraftMatrixChanged(IInventory* iinventory) override;
    void onCraftGuiClosed(EntityPlayer* entityplayer) override;
    ItemStack* transferStackInSlot(int i) override;

private:
    void addCraftingSlots(EntityPlayer* entityplayer);
};

} // namespace RevisionEngine
