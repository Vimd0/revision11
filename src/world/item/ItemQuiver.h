#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class InventoryPlayer;
class ItemStack;

// Quiver that stores arrows for the bow.
class ItemQuiver : public Item
{
public:
    static constexpr int MaxArrows = 256;

    explicit ItemQuiver(int i);

    int getMaxDamage() override;
    ItemStack* onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer) override;
    bool getCustomDamageBar(ItemStack* itemstack, int& width, int& colour) override;

    static int getArrowCount(const ItemStack* itemstack);
    static int storeArrows(ItemStack* stack, InventoryPlayer* inventory);
    static bool hasArrow(InventoryPlayer* inventory);
    static bool consumeArrow(InventoryPlayer* inventory);
};

} // namespace RevisionEngine
