#pragma once

#include "world/inventory/InventoryBasic.h"

namespace RevisionEngine
{

class ContainerEnchantment;

class SlotEnchantmentTable : public InventoryBasic
{
public:
    SlotEnchantmentTable(ContainerEnchantment* container, const std::string& name, int size);

    int getInventoryStackLimit() override;
    void onInventoryChanged() override;

private:
    ContainerEnchantment* container;
};

} // namespace RevisionEngine
