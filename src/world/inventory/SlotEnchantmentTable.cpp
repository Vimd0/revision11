#include "world/inventory/SlotEnchantmentTable.h"

#include "world/inventory/ContainerEnchantment.h"

namespace RevisionEngine
{

SlotEnchantmentTable::SlotEnchantmentTable(ContainerEnchantment* containerenchantment, const std::string& s, int i) : InventoryBasic(s, i), container(containerenchantment)
{
}

int SlotEnchantmentTable::getInventoryStackLimit()
{
    return 1;
}

void SlotEnchantmentTable::onInventoryChanged()
{
    InventoryBasic::onInventoryChanged();
    container->onCraftMatrixChanged(this);
}

} // namespace RevisionEngine
