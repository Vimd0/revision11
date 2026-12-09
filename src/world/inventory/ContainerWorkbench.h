#pragma once

#include "world/inventory/Container.h"

namespace RevisionEngine
{

class EntityPlayer;
class InventoryCrafting;
class InventoryCraftResult;
class InventoryPlayer;
class World;

// Workbench container with the 3x3 crafting grid.
class ContainerWorkbench : public Container
{
public:
    InventoryCrafting* craftMatrix;
    InventoryCraftResult* craftResult;
    EntityPlayer* entityPlayer;
    World* worldObj;
    int xCraft;
    int yCraft;
    int zCraft;
    int craftTick;

    ContainerWorkbench(InventoryPlayer* inventoryplayer, World* world, int i, int j, int k);
    ~ContainerWorkbench() override;

    bool canInteractWith(EntityPlayer* entityplayer) override;
    void onCraftMatrixChanged(IInventory* iinventory) override;
    void onCraftGuiClosed(EntityPlayer* entityplayer) override;
    ItemStack* transferStackInSlot(int i) override;
};

} // namespace RevisionEngine
