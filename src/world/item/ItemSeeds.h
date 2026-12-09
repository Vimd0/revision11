#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class ItemSeeds : public Item
{
public:
    ItemSeeds(int i, int j, int k);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;

private:
    int blockType;
    int plantableBlock;
};

} // namespace RevisionEngine
