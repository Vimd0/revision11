#pragma once

namespace RevisionEngine
{

class Container;
class ItemStack;

class ICrafting
{
public:
    virtual ~ICrafting() = default;
    virtual void updateCraftingInventorySlot(Container* container, int i, ItemStack* itemstack) = 0;
    virtual void updateCraftingInventoryInfo(Container* container, int i, int j) = 0;
};

} // namespace RevisionEngine
