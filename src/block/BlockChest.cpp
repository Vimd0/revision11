#include "block/BlockChest.h"

#include "block/Block.h"
#include "entity/EntityItem.h"
#include "entity/EntityLiving.h"
#include "entity/EntityPlayer.h"
#include "world/IBlockAccess.h"
#include "inventory/IInventory.h"
#include "inventory/InventoryLargeChest.h"
#include "item/ItemStack.h"
#include "block/Material.h"
#include "tileentity/TileEntityChest.h"
#include "world/World.h"
#include "nbt/NBTTagCompound.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockChest::BlockChest(int i) : BlockContainer(i, Material::wood)
{
    random = new RevisionEngine::util::Random();
    blockIndexInTexture = 26;
}

bool BlockChest::isOpaqueCube()
{
    return false;
}

bool BlockChest::renderAsNormalBlock()
{
    return false;
}

int BlockChest::getRenderType()
{
    return 22;
}

void BlockChest::onBlockAdded(World* world, int i, int j, int k)
{
    BlockContainer::onBlockAdded(world, i, j, k);
    unifyAdjacentChests(world, i, j, k);
    int l = world->getBlockId(i, j, k - 1);
    int i1 = world->getBlockId(i, j, k + 1);
    int j1 = world->getBlockId(i - 1, j, k);
    int k1 = world->getBlockId(i + 1, j, k);
    if (l == blockID)
    {
        unifyAdjacentChests(world, i, j, k - 1);
    }
    if (i1 == blockID)
    {
        unifyAdjacentChests(world, i, j, k + 1);
    }
    if (j1 == blockID)
    {
        unifyAdjacentChests(world, i - 1, j, k);
    }
    if (k1 == blockID)
    {
        unifyAdjacentChests(world, i + 1, j, k);
    }
}

void BlockChest::onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving)
{
    int l = world->getBlockId(i, j, k - 1);
    int i1 = world->getBlockId(i, j, k + 1);
    int j1 = world->getBlockId(i - 1, j, k);
    int k1 = world->getBlockId(i + 1, j, k);
    int byte0 = 0;
    int l1 = RevisionEngine::util::MathHelper::floor_double((double)((entityliving->rotationYaw * 4.0f) / 360.0f) + 0.5) & 3;
    if (l1 == 0)
    {
        byte0 = 2;
    }
    if (l1 == 1)
    {
        byte0 = 5;
    }
    if (l1 == 2)
    {
        byte0 = 3;
    }
    if (l1 == 3)
    {
        byte0 = 4;
    }
    if (l != blockID && i1 != blockID && j1 != blockID && k1 != blockID)
    {
        world->setBlockMetadataWithNotify(i, j, k, byte0);
    }
    else
    {
        if ((l == blockID || i1 == blockID) && (byte0 == 4 || byte0 == 5))
        {
            if (l == blockID)
            {
                world->setBlockMetadataWithNotify(i, j, k - 1, byte0);
            }
            else
            {
                world->setBlockMetadataWithNotify(i, j, k + 1, byte0);
            }
            world->setBlockMetadataWithNotify(i, j, k, byte0);
        }
        if ((j1 == blockID || k1 == blockID) && (byte0 == 2 || byte0 == 3))
        {
            if (j1 == blockID)
            {
                world->setBlockMetadataWithNotify(i - 1, j, k, byte0);
            }
            else
            {
                world->setBlockMetadataWithNotify(i + 1, j, k, byte0);
            }
            world->setBlockMetadataWithNotify(i, j, k, byte0);
        }
    }
}

int BlockChest::getBlockTextureFromSide(int i)
{
    if (i == 1)
    {
        return blockIndexInTexture - 1;
    }
    if (i == 0)
    {
        return blockIndexInTexture - 1;
    }
    if (i == 3)
    {
        return blockIndexInTexture + 1;
    }
    else
    {
        return blockIndexInTexture;
    }
}

int BlockChest::getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    if (l == 1)
    {
        return blockIndexInTexture - 1;
    }
    if (l == 0)
    {
        return blockIndexInTexture - 1;
    }
    int i1 = iblockaccess->getBlockId(i, j, k - 1);
    int j1 = iblockaccess->getBlockId(i, j, k + 1);
    int k1 = iblockaccess->getBlockId(i - 1, j, k);
    int l1 = iblockaccess->getBlockId(i + 1, j, k);
    if (i1 == blockID || j1 == blockID)
    {
        if (l == 2 || l == 3)
        {
            return blockIndexInTexture;
        }
        int i2 = 0;
        if (i1 == blockID)
        {
            i2 = -1;
        }
        int k2 = iblockaccess->getBlockId(i - 1, j, i1 != blockID ? k + 1 : k - 1);
        int i3 = iblockaccess->getBlockId(i + 1, j, i1 != blockID ? k + 1 : k - 1);
        if (l == 4)
        {
            i2 = -1 - i2;
        }
        int byte1 = 5;
        if ((Block::opaqueCubeLookup[k1] || Block::opaqueCubeLookup[k2]) && !Block::opaqueCubeLookup[l1] && !Block::opaqueCubeLookup[i3])
        {
            byte1 = 5;
        }
        if ((Block::opaqueCubeLookup[l1] || Block::opaqueCubeLookup[i3]) && !Block::opaqueCubeLookup[k1] && !Block::opaqueCubeLookup[k2])
        {
            byte1 = 4;
        }
        return (l != byte1 ? blockIndexInTexture + 32 : blockIndexInTexture + 16) + i2;
    }
    if (k1 == blockID || l1 == blockID)
    {
        if (l == 4 || l == 5)
        {
            return blockIndexInTexture;
        }
        int j2 = 0;
        if (k1 == blockID)
        {
            j2 = -1;
        }
        int l2 = iblockaccess->getBlockId(k1 != blockID ? i + 1 : i - 1, j, k - 1);
        int j3 = iblockaccess->getBlockId(k1 != blockID ? i + 1 : i - 1, j, k + 1);
        if (l == 3)
        {
            j2 = -1 - j2;
        }
        int byte2 = 3;
        if ((Block::opaqueCubeLookup[i1] || Block::opaqueCubeLookup[l2]) && !Block::opaqueCubeLookup[j1] && !Block::opaqueCubeLookup[j3])
        {
            byte2 = 3;
        }
        if ((Block::opaqueCubeLookup[j1] || Block::opaqueCubeLookup[j3]) && !Block::opaqueCubeLookup[i1] && !Block::opaqueCubeLookup[l2])
        {
            byte2 = 2;
        }
        return (l != byte2 ? blockIndexInTexture + 32 : blockIndexInTexture + 16) + j2;
    }
    int byte0 = 3;
    if (Block::opaqueCubeLookup[i1] && !Block::opaqueCubeLookup[j1])
    {
        byte0 = 3;
    }
    if (Block::opaqueCubeLookup[j1] && !Block::opaqueCubeLookup[i1])
    {
        byte0 = 2;
    }
    if (Block::opaqueCubeLookup[k1] && !Block::opaqueCubeLookup[l1])
    {
        byte0 = 5;
    }
    if (Block::opaqueCubeLookup[l1] && !Block::opaqueCubeLookup[k1])
    {
        byte0 = 4;
    }
    return l != byte0 ? blockIndexInTexture : blockIndexInTexture + 1;
}

bool BlockChest::canPlaceBlockAt(World* world, int i, int j, int k)
{
    int l = 0;
    if (world->getBlockId(i - 1, j, k) == blockID)
    {
        l++;
    }
    if (world->getBlockId(i + 1, j, k) == blockID)
    {
        l++;
    }
    if (world->getBlockId(i, j, k - 1) == blockID)
    {
        l++;
    }
    if (world->getBlockId(i, j, k + 1) == blockID)
    {
        l++;
    }
    if (l > 1)
    {
        return false;
    }
    if (isThereANeighborChest(world, i - 1, j, k))
    {
        return false;
    }
    if (isThereANeighborChest(world, i + 1, j, k))
    {
        return false;
    }
    if (isThereANeighborChest(world, i, j, k - 1))
    {
        return false;
    }
    return !isThereANeighborChest(world, i, j, k + 1);
}

bool BlockChest::isThereANeighborChest(World* world, int i, int j, int k)
{
    if (world->getBlockId(i, j, k) != blockID)
    {
        return false;
    }
    if (world->getBlockId(i - 1, j, k) == blockID)
    {
        return true;
    }
    if (world->getBlockId(i + 1, j, k) == blockID)
    {
        return true;
    }
    if (world->getBlockId(i, j, k - 1) == blockID)
    {
        return true;
    }
    return world->getBlockId(i, j, k + 1) == blockID;
}

void BlockChest::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    BlockContainer::onNeighborBlockChange(world, i, j, k, l);
    TileEntityChest* tileentitychest = static_cast<TileEntityChest*>(world->getBlockTileEntity(i, j, k));
    if (tileentitychest != nullptr)
    {
        tileentitychest->updateContainingBlockInfo();
    }
}

void BlockChest::onBlockRemoval(World* world, int i, int j, int k)
{
    TileEntityChest* tileentitychest = static_cast<TileEntityChest*>(world->getBlockTileEntity(i, j, k));
    if (tileentitychest != nullptr)
    {
        for (int l = 0; l < tileentitychest->getSizeInventory(); l++)
        {
            ItemStack* itemstack = tileentitychest->getStackInSlot(l);
            if (itemstack == nullptr)
            {
                continue;
            }
            float f = random->nextFloat() * 0.8f + 0.1f;
            float f1 = random->nextFloat() * 0.8f + 0.1f;
            float f2 = random->nextFloat() * 0.8f + 0.1f;
            while (itemstack->stackSize > 0)
            {
                int i1 = random->nextInt(21) + 10;
                if (i1 > itemstack->stackSize)
                {
                    i1 = itemstack->stackSize;
                }
                itemstack->stackSize -= i1;
                EntityItem* entityitem = new EntityItem(world, (float)i + f, (float)j + f1, (float)k + f2, new ItemStack(itemstack->itemID, i1, itemstack->getItemDamage()));
                float f3 = 0.05f;
                entityitem->motionX = (float)random->nextGaussian() * f3;
                entityitem->motionY = (float)random->nextGaussian() * f3 + 0.2f;
                entityitem->motionZ = (float)random->nextGaussian() * f3;
                if (itemstack->hasTagCompound())
                {
                    entityitem->item->setTagCompound(static_cast<nbt::NBTTagCompound*>(itemstack->getTagCompound()->cloneTag()));
                }
                world->spawnEntityInWorld(entityitem);
            }
        }
    }
    BlockContainer::onBlockRemoval(world, i, j, k);
}

bool BlockChest::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    IInventory* obj = static_cast<IInventory*>(static_cast<TileEntityChest*>(world->getBlockTileEntity(i, j, k)));
    if (obj == nullptr)
    {
        return true;
    }
    if (world->isBlockNormalCube(i, j + 1, k))
    {
        return true;
    }
    if (world->getBlockId(i - 1, j, k) == blockID && world->isBlockNormalCube(i - 1, j + 1, k))
    {
        return true;
    }
    if (world->getBlockId(i + 1, j, k) == blockID && world->isBlockNormalCube(i + 1, j + 1, k))
    {
        return true;
    }
    if (world->getBlockId(i, j, k - 1) == blockID && world->isBlockNormalCube(i, j + 1, k - 1))
    {
        return true;
    }
    if (world->getBlockId(i, j, k + 1) == blockID && world->isBlockNormalCube(i, j + 1, k + 1))
    {
        return true;
    }
    if (world->getBlockId(i - 1, j, k) == blockID)
    {
        obj = new InventoryLargeChest("Large chest", static_cast<TileEntityChest*>(world->getBlockTileEntity(i - 1, j, k)), obj);
    }
    if (world->getBlockId(i + 1, j, k) == blockID)
    {
        obj = new InventoryLargeChest("Large chest", obj, static_cast<TileEntityChest*>(world->getBlockTileEntity(i + 1, j, k)));
    }
    if (world->getBlockId(i, j, k - 1) == blockID)
    {
        obj = new InventoryLargeChest("Large chest", static_cast<TileEntityChest*>(world->getBlockTileEntity(i, j, k - 1)), obj);
    }
    if (world->getBlockId(i, j, k + 1) == blockID)
    {
        obj = new InventoryLargeChest("Large chest", obj, static_cast<TileEntityChest*>(world->getBlockTileEntity(i, j, k + 1)));
    }
    if (world->multiplayerWorld)
    {
        return true;
    }
    else
    {
        entityplayer->displayGUIChest(obj);
        return true;
    }
}

TileEntity* BlockChest::getBlockEntity()
{
    return new TileEntityChest();
}

void BlockChest::unifyAdjacentChests(World* world, int i, int j, int k)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    int l = world->getBlockId(i, j, k - 1);
    int i1 = world->getBlockId(i, j, k + 1);
    int j1 = world->getBlockId(i - 1, j, k);
    int k1 = world->getBlockId(i + 1, j, k);
    int byte0 = 4;
    if (l == blockID || i1 == blockID)
    {
        int l1 = world->getBlockId(i - 1, j, l != blockID ? k + 1 : k - 1);
        int j2 = world->getBlockId(i + 1, j, l != blockID ? k + 1 : k - 1);
        byte0 = 5;
        int l2 = -1;
        if (l == blockID)
        {
            l2 = world->getBlockMetadata(i, j, k - 1);
        }
        else
        {
            l2 = world->getBlockMetadata(i, j, k + 1);
        }
        if (l2 == 4)
        {
            byte0 = 4;
        }
        if ((Block::opaqueCubeLookup[j1] || Block::opaqueCubeLookup[l1]) && !Block::opaqueCubeLookup[k1] && !Block::opaqueCubeLookup[j2])
        {
            byte0 = 5;
        }
        if ((Block::opaqueCubeLookup[k1] || Block::opaqueCubeLookup[j2]) && !Block::opaqueCubeLookup[j1] && !Block::opaqueCubeLookup[l1])
        {
            byte0 = 4;
        }
    }
    else if (j1 == blockID || k1 == blockID)
    {
        int i2 = world->getBlockId(j1 != blockID ? i + 1 : i - 1, j, k - 1);
        int k2 = world->getBlockId(j1 != blockID ? i + 1 : i - 1, j, k + 1);
        byte0 = 3;
        int i3 = -1;
        if (j1 == blockID)
        {
            i3 = world->getBlockMetadata(i - 1, j, k);
        }
        else
        {
            i3 = world->getBlockMetadata(i + 1, j, k);
        }
        if (i3 == 2)
        {
            byte0 = 2;
        }
        if ((Block::opaqueCubeLookup[l] || Block::opaqueCubeLookup[i2]) && !Block::opaqueCubeLookup[i1] && !Block::opaqueCubeLookup[k2])
        {
            byte0 = 3;
        }
        if ((Block::opaqueCubeLookup[i1] || Block::opaqueCubeLookup[k2]) && !Block::opaqueCubeLookup[l] && !Block::opaqueCubeLookup[i2])
        {
            byte0 = 2;
        }
    }
    else
    {
        byte0 = 3;
        if (Block::opaqueCubeLookup[l] && !Block::opaqueCubeLookup[i1])
        {
            byte0 = 3;
        }
        if (Block::opaqueCubeLookup[i1] && !Block::opaqueCubeLookup[l])
        {
            byte0 = 2;
        }
        if (Block::opaqueCubeLookup[j1] && !Block::opaqueCubeLookup[k1])
        {
            byte0 = 5;
        }
        if (Block::opaqueCubeLookup[k1] && !Block::opaqueCubeLookup[j1])
        {
            byte0 = 4;
        }
    }
    world->setBlockMetadataWithNotify(i, j, k, byte0);
}

} // namespace RevisionEngine
