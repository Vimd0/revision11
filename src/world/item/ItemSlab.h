#pragma once

#include "world/item/ItemBlock.h"

#include <string>

namespace RevisionEngine
{

class World;

// Places a slab or merges two slabs into a full block.
class ItemSlab : public ItemBlock
{
public:
    ItemSlab(int i, Block* halfSlab, Block* doubleSlab, bool isFullBlock);

    int getIconFromDamage(int i) override;
    int getMetadata(int i) override;
    std::string getItemNameIS(ItemStack* itemstack) override;
    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;

private:
    bool func_77888_a(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l);

    Block* theHalfSlab;
    Block* doubleSlab;
    bool isFullBlock;
};

} // namespace RevisionEngine
