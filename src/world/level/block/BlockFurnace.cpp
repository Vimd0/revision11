#include "world/level/block/BlockFurnace.h"

#include "world/entity/item/EntityItem.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/IBlockAccess.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntityFurnace.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

bool BlockFurnace::keepFurnaceInventory = false;

BlockFurnace::BlockFurnace(int i, bool flag) : BlockContainer(i, Material::rock), isActive(flag)
{
    furnaceRand = new RevisionEngine::util::Random();
    blockIndexInTexture = 45;
}

bool BlockFurnace::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (world->multiplayerWorld)
    {
        return true;
    }
    TileEntityFurnace* te = static_cast<TileEntityFurnace*>(world->getBlockTileEntity(i, j, k));
    if (te != nullptr)
    {
        entityplayer->displayGUIFurnace(te);
    }
    return true;
}

TileEntity* BlockFurnace::getBlockEntity()
{
    return new TileEntityFurnace();
}

int BlockFurnace::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Block::stoneOvenIdle->blockID;
}

void BlockFurnace::onBlockAdded(World* world, int i, int j, int k)
{
    BlockContainer::onBlockAdded(world, i, j, k);
    setDefaultDirection(world, i, j, k);
}

void BlockFurnace::setDefaultDirection(World* world, int i, int j, int k)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    int l = world->getBlockId(i, j, k - 1);
    int i1 = world->getBlockId(i, j, k + 1);
    int j1 = world->getBlockId(i - 1, j, k);
    int k1 = world->getBlockId(i + 1, j, k);
    char byte0 = 3;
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
    world->setBlockMetadataWithNotify(i, j, k, byte0);
}

int BlockFurnace::getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    (void)i;
    (void)j;
    (void)k;
    if (l == 1)
    {
        return blockIndexInTexture + 17;
    }
    if (l == 0)
    {
        return blockIndexInTexture + 17;
    }
    int i1 = iblockaccess->getBlockMetadata(i, j, k);
    if (l != i1)
    {
        return blockIndexInTexture;
    }
    if (isActive)
    {
        return blockIndexInTexture + 16;
    }
    else
    {
        return blockIndexInTexture - 1;
    }
}

void BlockFurnace::randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    if (!isActive)
    {
        return;
    }
    int l = world->getBlockMetadata(i, j, k);
    float f = (float)i + 0.5f;
    float f1 = (float)j + 0.0f + (random.nextFloat() * 6.0f) / 16.0f;
    float f2 = (float)k + 0.5f;
    float f3 = 0.52f;
    float f4 = random.nextFloat() * 0.6f - 0.3f;
    if (l == 4)
    {
        world->spawnParticle("smoke", f - f3, f1, f2 + f4, 0.0, 0.0, 0.0);
        world->spawnParticle("flame", f - f3, f1, f2 + f4, 0.0, 0.0, 0.0);
    }
    else if (l == 5)
    {
        world->spawnParticle("smoke", f + f3, f1, f2 + f4, 0.0, 0.0, 0.0);
        world->spawnParticle("flame", f + f3, f1, f2 + f4, 0.0, 0.0, 0.0);
    }
    else if (l == 2)
    {
        world->spawnParticle("smoke", f + f4, f1, f2 - f3, 0.0, 0.0, 0.0);
        world->spawnParticle("flame", f + f4, f1, f2 - f3, 0.0, 0.0, 0.0);
    }
    else if (l == 3)
    {
        world->spawnParticle("smoke", f + f4, f1, f2 + f3, 0.0, 0.0, 0.0);
        world->spawnParticle("flame", f + f4, f1, f2 + f3, 0.0, 0.0, 0.0);
    }
}

int BlockFurnace::getBlockTextureFromSide(int i)
{
    if (i == 1)
    {
        return blockIndexInTexture + 17;
    }
    if (i == 0)
    {
        return blockIndexInTexture + 17;
    }
    if (i == 3)
    {
        return blockIndexInTexture - 1;
    }
    else
    {
        return blockIndexInTexture;
    }
}

void BlockFurnace::onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving)
{
    int l = RevisionEngine::util::MathHelper::floor_double((double)((entityliving->rotationYaw * 4.0f) / 360.0f) + 0.5) & 3;
    if (l == 0)
    {
        world->setBlockMetadataWithNotify(i, j, k, 2);
    }
    if (l == 1)
    {
        world->setBlockMetadataWithNotify(i, j, k, 5);
    }
    if (l == 2)
    {
        world->setBlockMetadataWithNotify(i, j, k, 3);
    }
    if (l == 3)
    {
        world->setBlockMetadataWithNotify(i, j, k, 4);
    }
}

void BlockFurnace::onBlockRemoval(World* world, int i, int j, int k)
{
    if (!keepFurnaceInventory)
    {
        TileEntityFurnace* tileentityfurnace = static_cast<TileEntityFurnace*>(world->getBlockTileEntity(i, j, k));
        if (tileentityfurnace != nullptr)
        {
            for (int l = 0; l < tileentityfurnace->getSizeInventory(); l++)
            {
                ItemStack* itemstack = tileentityfurnace->getStackInSlot(l);
                if (itemstack == nullptr)
                {
                    continue;
                }
                float f = furnaceRand->nextFloat() * 0.8f + 0.1f;
                float f1 = furnaceRand->nextFloat() * 0.8f + 0.1f;
                float f2 = furnaceRand->nextFloat() * 0.8f + 0.1f;
                do
                {
                    if (itemstack->stackSize <= 0)
                    {
                        break;
                    }
                    int i1 = furnaceRand->nextInt(21) + 10;
                    if (i1 > itemstack->stackSize)
                    {
                        i1 = itemstack->stackSize;
                    }
                    itemstack->stackSize -= i1;
                    EntityItem* entityitem = new EntityItem(world, (float)i + f, (float)j + f1, (float)k + f2, new ItemStack(itemstack->itemID, i1, itemstack->getItemDamage()));
                    float f3 = 0.05f;
                    entityitem->motionX = (float)furnaceRand->nextGaussian() * f3;
                    entityitem->motionY = (float)furnaceRand->nextGaussian() * f3 + 0.2f;
                    entityitem->motionZ = (float)furnaceRand->nextGaussian() * f3;
                    world->spawnEntityInWorld(entityitem);
                }
                while (true);
            }
        }
    }
    BlockContainer::onBlockRemoval(world, i, j, k);
}

void BlockFurnace::updateFurnaceBlockState(bool flag, World* world, int i, int j, int k)
{
    int l = world->getBlockMetadata(i, j, k);
    TileEntityFurnace* te = static_cast<TileEntityFurnace*>(world->getBlockTileEntity(i, j, k));
    keepFurnaceInventory = true;
    if (flag)
    {
        world->setBlockWithNotify(i, j, k, Block::stoneOvenActive->blockID);
    }
    else
    {
        world->setBlockWithNotify(i, j, k, Block::stoneOvenIdle->blockID);
    }
    keepFurnaceInventory = false;
    world->setBlockMetadataWithNotify(i, j, k, l);
    if (te != nullptr)
    {
        te->validate();
        world->setBlockTileEntity(i, j, k, te);
    }
}

} // namespace RevisionEngine
