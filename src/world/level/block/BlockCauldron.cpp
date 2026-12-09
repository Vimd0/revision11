#include "world/level/block/BlockCauldron.h"

#include "world/entity/item/EntityItem.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemPotion.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/level/World.h"

namespace RevisionEngine
{

BlockCauldron::BlockCauldron(int i) : Block(i, Material::iron)
{
    blockIndexInTexture = 154;
}

int BlockCauldron::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)j;
    if (i == 1)
    {
        return 138;
    }
    return i != 0 ? 154 : 155;
}

void BlockCauldron::getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist)
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.3125f, 1.0f);
    Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    float f = 0.125f;
    setBlockBounds(0.0f, 0.0f, 0.0f, f, 1.0f, 1.0f);
    Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, f);
    Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    setBlockBounds(1.0f - f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    setBlockBounds(0.0f, 0.0f, 1.0f - f, 1.0f, 1.0f, 1.0f);
    Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    setBlockBoundsForItemRender();
}

void BlockCauldron::setBlockBoundsForItemRender()
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
}

bool BlockCauldron::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    (void)i;
    (void)j;
    (void)k;
    if (world->multiplayerWorld)
    {
        return true;
    }
    ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
    if (itemstack == nullptr)
    {
        return true;
    }
    int l = world->getBlockMetadata(i, j, k);
    if (itemstack->itemID == Item::bucketWater->shiftedIndex)
    {
        if (l < 3)
        {
            if (!entityplayer->capabilities->depleteBuckets)
            {
                entityplayer->inventory->setInventorySlotContents(entityplayer->inventory->currentItem, new ItemStack(Item::bucketEmpty));
            }
            world->setBlockMetadataWithNotify(i, j, k, 3);
        }
        return true;
    }
    if (itemstack->itemID == Item::glassBottle->shiftedIndex && l > 0)
    {
        ItemStack* itemstack1 = new ItemStack(Item::potion, 1, 0);
        if (!entityplayer->inventory->addItemStackToInventory(itemstack1))
        {
            world->spawnEntityInWorld(new EntityItem(world, (double)i + 0.5, (double)j + 1.5, (double)k + 0.5, itemstack1));
        }
        itemstack->stackSize--;
        if (itemstack->stackSize <= 0)
        {
            entityplayer->inventory->setInventorySlotContents(entityplayer->inventory->currentItem, nullptr);
        }
        world->setBlockMetadataWithNotify(i, j, k, l - 1);
    }
    return true;
}

bool BlockCauldron::isOpaqueCube()
{
    return false;
}

int BlockCauldron::getRenderType()
{
    return 24;
}

bool BlockCauldron::renderAsNormalBlock()
{
    return false;
}

int BlockCauldron::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::cauldron->shiftedIndex;
}

} // namespace RevisionEngine
