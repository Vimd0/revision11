#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class Block;

// Places sugar cane on valid ground.
class ItemReed : public Item
{
public:
    ItemReed(int i, Block* block);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;

private:
    int spawnID;
};

} // namespace RevisionEngine
