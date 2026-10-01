#include "inventory/SlotArmor.h"

#include "block/Block.h"
#include "inventory/InventoryPlayer.h"
#include "item/Item.h"
#include "item/ItemArmor.h"
#include "item/ItemStack.h"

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

