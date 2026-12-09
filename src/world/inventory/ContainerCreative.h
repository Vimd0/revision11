#pragma once

#include "world/inventory/Container.h"

#include <vector>

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;

// Creative item picker backed by a fake inventory.
class ContainerCreative : public Container
{
public:
    std::vector<ItemStack*> itemList;

    explicit ContainerCreative(EntityPlayer* entityplayer);
    ~ContainerCreative() override;

    bool canInteractWith(EntityPlayer* entityplayer) override;
    ItemStack* transferStackInSlot(int i) override;
    void scrollTo(float f);

protected:
    void retrySlotClick(int i, int j, bool flag, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine

