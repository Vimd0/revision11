#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

// Saddle that lets the player ride a pig.
class ItemSaddle : public Item
{
public:
    ItemSaddle(int i);

    void useItemOnEntity(ItemStack* itemstack, EntityLiving* entityliving) override;
    bool hitEntity(ItemStack* itemstack, EntityLiving* entityliving, EntityLiving* entityliving1) override;
};

} // namespace RevisionEngine
