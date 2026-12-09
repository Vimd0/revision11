#pragma once

#include "world/item/Item.h"
#include "world/item/EnumToolMaterial.h"

namespace RevisionEngine
{

// Hoe that turns dirt or grass into farmland.
class ItemHoe : public Item
{
public:
    ItemHoe(int i, EnumToolMaterial enumtoolmaterial);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
    bool isFull3D() override;
};

} // namespace RevisionEngine
