#pragma once

#include "world/item/Item.h"

namespace RevisionEngine
{

class Block;
class Material;
class World;

// Places a two-block door with the correct hinge side.
class ItemDoor : public Item
{
public:
    ItemDoor(int i, Material* material);

    bool onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l) override;

    static void placeDoorBlock(World* world, int i, int j, int k, int l, Block* block);

private:
    Material* doorMaterial;
};

} // namespace RevisionEngine
