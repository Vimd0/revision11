#include "world/inventory/SlotArmor.h"

#include "world/level/block/Block.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemArmor.h"
#include "world/item/ItemStack.h"

namespace RevisionEngine
{

SlotArmor::SlotArmor(ContainerPlayer*, InventoryPlayer* inventoryplayer, int i, int j, int k, int l) : Slot(inventoryplayer, i, j, k), armorType(l)
{
}

bool SlotArmor::isItemValid(ItemStack* itemstack)
{
    if (itemstack == nullptr || itemstack->getItem() == nullptr)
    {
        return false;
    }
    if (dynamic_cast<ItemArmor*>(itemstack->getItem()) != nullptr)
    {
        return dynamic_cast<ItemArmor*>(itemstack->getItem())->armorType == armorType;
    }
    if (itemstack->getItem()->shiftedIndex == Block::pumpkin->blockID)
    {
        return armorType == 0;
    }
    return false;
}

int SlotArmor::getBackgroundIconIndex()
{
    return ItemArmor::func_94602_b(armorType);
}

} // namespace RevisionEngine

