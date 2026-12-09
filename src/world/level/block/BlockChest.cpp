#include "world/level/block/BlockChest.h"

#include "world/level/block/Block.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/IBlockAccess.h"
#include "world/inventory/IInventory.h"
#include "world/inventory/InventoryLargeChest.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntityChest.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "util/EnvironmentMode.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockChest::BlockChest(int i) : BlockContainer(i, Material::wood)
{
    random = new RevisionEngine::util::Random();
    // Java 1.5.2 registers this block's icon as "wood".
    blockIndexInTexture = 4;
}

bool BlockChest::isOpaqueCube()
{
    // b1.7.3 chests are ordinary opaque full cubes.
    return util::EnvironmentMode::isBetaTerrain();
}

bool BlockChest::renderAsNormalBlock()
{
    return util::EnvironmentMode::isBetaTerrain();
}

int BlockChest::getRenderType()
{
    // Beta renders chests through the terrain atlas and the
    // standard block renderer; Java uses the tile-entity chest model.
    return util::EnvironmentMode::isBetaTerrain() ? 0 : 22;
}

int BlockChest::getBlockTextureFromSide(int i)
{
    if (!util::EnvironmentMode::isBetaTerrain())
    {
        return blockIndexInTexture;
    }
    // b1.7.3: 25 is the lid/base tile, 27 the back side and 26 the front/sides.
    if (i == 1 || i == 0)
    {
        return 25;
    }
    if (i == 3)
    {
        return 27;
    }
    return 26;
}

int BlockChest::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (!util::EnvironmentMode::isBetaTerrain())
    {
        return Block::getBlockTextureFromSideAndMetadata(i, j);
    }
    return getBlockTextureFromSide(i);
}

int BlockChest::getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    if (!util::EnvironmentMode::isBetaTerrain())
    {
        return Block::getBlockTexture(iblockaccess, i, j, k, l);
    }

    // b1.7.3: The two chest halves select the left/right double-chest tiles 
    // (42/58) based on the adjacent chest and the surrounding opaque blocks.
    auto isOpaque = [iblockaccess](int x, int y, int z) { return iblockaccess->isBlockOpaqueCube(x, y, z); };
    if (l == 1 || l == 0)
    {
        return 25;
    }
    const int zNeg = iblockaccess->getBlockId(i, j, k - 1);
    const int zPos = iblockaccess->getBlockId(i, j, k + 1);
    const int xNeg = iblockaccess->getBlockId(i - 1, j, k);
    const int xPos = iblockaccess->getBlockId(i + 1, j, k);
    if (zNeg == blockID || zPos == blockID)
    {
        if (l == 2 || l == 3)
        {
            return 26;
        }
        int sideOffset = 0;
        if (zNeg == blockID)
        {
            sideOffset = -1;
        }
        const int zProbe = zNeg != blockID ? k + 1 : k - 1;
        if (l == 4)
        {
            sideOffset = -1 - sideOffset;
        }
        int preferred = 5;
        if ((isOpaque(i - 1, j, k) || isOpaque(i - 1, j, zProbe)) && !isOpaque(i + 1, j, k) && !isOpaque(i + 1, j, zProbe))
        {
            preferred = 5;
        }
        if ((isOpaque(i + 1, j, k) || isOpaque(i + 1, j, zProbe)) && !isOpaque(i - 1, j, k) && !isOpaque(i - 1, j, zProbe))
        {
            preferred = 4;
        }
        return (l != preferred ? 58 : 42) + sideOffset;
    }
    if (xNeg == blockID || xPos == blockID)
    {
        if (l == 4 || l == 5)
        {
            return 26;
        }
        int sideOffset = 0;
        if (xNeg == blockID)
        {
            sideOffset = -1;
        }
        const int xProbe = xNeg != blockID ? i + 1 : i - 1;
        if (l == 3)
        {
            sideOffset = -1 - sideOffset;
        }
        int preferred = 3;
        if ((isOpaque(i, j, k - 1) || isOpaque(xProbe, j, k - 1)) && !isOpaque(i, j, k + 1) && !isOpaque(xProbe, j, k + 1))
        {
            preferred = 3;
        }
        if ((isOpaque(i, j, k + 1) || isOpaque(xProbe, j, k + 1)) && !isOpaque(i, j, k - 1) && !isOpaque(xProbe, j, k - 1))
        {
            preferred = 2;
        }
        return (l != preferred ? 58 : 42) + sideOffset;
    }
    int preferred = 3;
    if (isOpaque(i, j, k - 1) && !isOpaque(i, j, k + 1))
    {
        preferred = 3;
    }
    if (isOpaque(i, j, k + 1) && !isOpaque(i, j, k - 1))
    {
        preferred = 2;
    }
    if (isOpaque(i - 1, j, k) && !isOpaque(i + 1, j, k))
    {
        preferred = 5;
    }
    if (isOpaque(i + 1, j, k) && !isOpaque(i - 1, j, k))
    {
        preferred = 4;
    }
    return l != preferred ? 26 : 27;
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
