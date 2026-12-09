#pragma once
#include "world/inventory/Container.h"
#include "world/inventory/IInventory.h"
#include <string>

namespace RevisionEngine
{
namespace util
{
class Random;
}
}

namespace RevisionEngine
{

class World;

// Enchanting table container with item and lapis slots.
class ContainerEnchantment : public Container
{
public:
    IInventory* tableInventory;
    long long nameSeed;
    int enchantLevels[3];

    ContainerEnchantment(InventoryPlayer* inventoryplayer, World* world, int i, int j, int k);
    ~ContainerEnchantment() override;

    void updateCraftingResults() override;
    void updateProgressBar(int i, int j) override;
    void onCraftMatrixChanged(IInventory* iinventory) override;
    bool enchantItem(EntityPlayer* entityplayer, int i) override;
    void onCraftGuiClosed(EntityPlayer* entityplayer) override;
    bool canInteractWith(EntityPlayer* entityplayer) override;
    ItemStack* transferStackInSlot(int i) override;

private:
    World* worldPointer;
    int field_40241_i;
    int field_40238_j;
    int field_40239_k;
    RevisionEngine::util::Random* field_40237_l;
};

} // namespace RevisionEngine
