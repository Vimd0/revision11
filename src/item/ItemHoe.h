#pragma once

#include "item/Item.h"
#include "item/EnumToolMaterial.h"

namespace RevisionEngine
{

class ItemHoe : public Item
{
public:
    ItemHoe(int i, EnumToolMaterial enumtoolmaterial);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;
    bool isFull3D() override;
};

} // namespace RevisionEngine
