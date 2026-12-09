#include "world/item/ItemDoor.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "util/MathHelper.h"

#include <cstdint>

namespace RevisionEngine
{

ItemDoor::ItemDoor(int i, Material* material) : Item(i), doorMaterial(material)
{
    maxStackSize = 1;
}

bool ItemDoor::onItemUse(ItemStack* itemstack, EntityPlayer* entityplayer, World* world, int i, int j, int k, int l)
{
    if (l != 1)
    {
        return false;
    }
    j++;
    Block* block;
    if (doorMaterial == Material::wood)
    {
        block = Block::doorWood;
    }
    else
    {
        block = Block::doorSteel;
    }
    if (!entityplayer->canPlayerEdit(i, j, k) || !entityplayer->canPlayerEdit(i, j + 1, k))
    {
        return false;
    }
    if (!block->canPlaceBlockAt(world, i, j, k))
    {
        return false;
    }
    else
    {
        int i1 = RevisionEngine::util::MathHelper::floor_double(static_cast<double>((static_cast<float>(entityplayer->rotationYaw) + 180.0f) * 4.0f / 360.0f) - 0.5) & 3;
        placeDoorBlock(world, i, j, k, i1, block);
        itemstack->stackSize--;
        return true;
    }
}

void ItemDoor::placeDoorBlock(World* world, int i, int j, int k, int l, Block* block)
{
    std::int8_t byte0 = 0;
    std::int8_t byte1 = 0;
    if (l == 0)
    {
        byte1 = 1;
    }
    if (l == 1)
    {
        byte0 = -1;
    }
    if (l == 2)
    {
        byte1 = -1;
    }
    if (l == 3)
    {
        byte0 = 1;
    }
    int i1 = (world->isBlockNormalCube(i - byte0, j, k - byte1) ? 1 : 0) + (world->isBlockNormalCube(i - byte0, j + 1, k - byte1) ? 1 : 0);
    int j1 = (world->isBlockNormalCube(i + byte0, j, k + byte1) ? 1 : 0) + (world->isBlockNormalCube(i + byte0, j + 1, k + byte1) ? 1 : 0);
    bool flag = world->getBlockId(i - byte0, j, k - byte1) == block->blockID || world->getBlockId(i - byte0, j + 1, k - byte1) == block->blockID;
    bool flag1 = world->getBlockId(i + byte0, j, k + byte1) == block->blockID || world->getBlockId(i + byte0, j + 1, k + byte1) == block->blockID;
    bool flag2 = false;
    if (flag && !flag1)
    {
        flag2 = true;
    }
    else if (j1 > i1)
    {
        flag2 = true;
    }
    if (flag2)
    {
        l = l - 1 & 3;
        l += 4;
    }
    world->editingBlocks = true;
    world->setBlockAndMetadataWithNotify(i, j, k, block->blockID, l);
    world->setBlockAndMetadataWithNotify(i, j + 1, k, block->blockID, l + 8);
    world->editingBlocks = false;
    world->notifyBlocksOfNeighborChange(i, j, k, block->blockID);
    world->notifyBlocksOfNeighborChange(i, j + 1, k, block->blockID);
}

} // namespace RevisionEngine
