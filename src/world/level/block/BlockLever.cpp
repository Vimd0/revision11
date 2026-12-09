#include "world/level/block/BlockLever.h"

#include "world/level/IBlockAccess.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockLever::BlockLever(int i, int j) : Block(i, j, Material::circuits)
{
}

RevisionEngine::util::AxisAlignedBB* BlockLever::getCollisionBoundingBoxFromPool(World*, int, int, int)
{
    return nullptr;
}

bool BlockLever::isOpaqueCube()
{
    return false;
}

bool BlockLever::renderAsNormalBlock()
{
    return false;
}

int BlockLever::getRenderType()
{
    return 12;
}

bool BlockLever::canPlaceBlockOnSide(World* world, int i, int j, int k, int l)
{
    if (l == 1 && world->isBlockNormalCube(i, j - 1, k))
    {
        return true;
    }
    if (l == 2 && world->isBlockNormalCube(i, j, k + 1))
    {
        return true;
    }
    if (l == 3 && world->isBlockNormalCube(i, j, k - 1))
    {
        return true;
    }
    if (l == 4 && world->isBlockNormalCube(i + 1, j, k))
    {
        return true;
    }
    return l == 5 && world->isBlockNormalCube(i - 1, j, k);
}

bool BlockLever::canPlaceBlockAt(World* world, int i, int j, int k)
{
    if (world->isBlockNormalCube(i - 1, j, k))
    {
        return true;
    }
    if (world->isBlockNormalCube(i + 1, j, k))
    {
        return true;
    }
    if (world->isBlockNormalCube(i, j, k - 1))
    {
        return true;
    }
    if (world->isBlockNormalCube(i, j, k + 1))
    {
        return true;
    }
    return world->isBlockNormalCube(i, j - 1, k);
}

void BlockLever::onBlockPlaced(World* world, int i, int j, int k, int l)
{
    int i1 = world->getBlockMetadata(i, j, k);
    int j1 = i1 & 8;
    i1 &= 7;
    i1 = -1;
    if (l == 1 && world->isBlockNormalCube(i, j - 1, k))
    {
        i1 = 5 + world->rand->nextInt(2);
    }
    if (l == 2 && world->isBlockNormalCube(i, j, k + 1))
    {
        i1 = 4;
    }
    if (l == 3 && world->isBlockNormalCube(i, j, k - 1))
    {
        i1 = 3;
    }
    if (l == 4 && world->isBlockNormalCube(i + 1, j, k))
    {
        i1 = 2;
    }
    if (l == 5 && world->isBlockNormalCube(i - 1, j, k))
    {
        i1 = 1;
    }
    if (i1 == -1)
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
        return;
    }
    else
    {
        world->setBlockMetadataWithNotify(i, j, k, i1 + j1);
        return;
    }
}

void BlockLever::onNeighborBlockChange(World* world, int i, int j, int k, int)
{
    if (checkIfAttachedToBlock(world, i, j, k))
    {
        int i1 = world->getBlockMetadata(i, j, k) & 7;
        bool flag = false;
        if (!world->isBlockNormalCube(i - 1, j, k) && i1 == 1)
        {
            flag = true;
        }
        if (!world->isBlockNormalCube(i + 1, j, k) && i1 == 2)
        {
            flag = true;
        }
        if (!world->isBlockNormalCube(i, j, k - 1) && i1 == 3)
        {
            flag = true;
        }
        if (!world->isBlockNormalCube(i, j, k + 1) && i1 == 4)
        {
            flag = true;
        }
        if (!world->isBlockNormalCube(i, j - 1, k) && i1 == 5)
        {
            flag = true;
        }
        if (!world->isBlockNormalCube(i, j - 1, k) && i1 == 6)
        {
            flag = true;
        }
        if (flag)
        {
            dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
            world->setBlockWithNotify(i, j, k, 0);
        }
    }
}

bool BlockLever::checkIfAttachedToBlock(World* world, int i, int j, int k)
{
    if (!canPlaceBlockAt(world, i, j, k))
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
        return false;
    }
    else
    {
        return true;
    }
}

void BlockLever::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = iblockaccess->getBlockMetadata(i, j, k) & 7;
    float f = 0.1875f;
    if (l == 1)
    {
        setBlockBounds(0.0f, 0.2f, 0.5f - f, f * 2.0f, 0.8f, 0.5f + f);
    }
    else if (l == 2)
    {
        setBlockBounds(1.0f - f * 2.0f, 0.2f, 0.5f - f, 1.0f, 0.8f, 0.5f + f);
    }
    else if (l == 3)
    {
        setBlockBounds(0.5f - f, 0.2f, 0.0f, 0.5f + f, 0.8f, f * 2.0f);
    }
    else if (l == 4)
    {
        setBlockBounds(0.5f - f, 0.2f, 1.0f - f * 2.0f, 0.5f + f, 0.8f, 1.0f);
    }
    else
    {
        float f1 = 0.25f;
        setBlockBounds(0.5f - f1, 0.0f, 0.5f - f1, 0.5f + f1, 0.6f, 0.5f + f1);
    }
}

void BlockLever::onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    blockActivated(world, i, j, k, entityplayer);
}

bool BlockLever::blockActivated(World* world, int i, int j, int k, EntityPlayer*)
{
    if (world->multiplayerWorld)
    {
        return true;
    }
    int l = world->getBlockMetadata(i, j, k);
    int i1 = l & 7;
    int j1 = 8 - (l & 8);
    world->setBlockMetadataWithNotify(i, j, k, i1 + j1);
    world->markBlocksDirty(i, j, k, i, j, k);
    world->playSoundEffect((double)i + 0.5, (double)j + 0.5, (double)k + 0.5, "random.click", 0.3f, j1 <= 0 ? 0.5f : 0.6f);
    world->notifyBlocksOfNeighborChange(i, j, k, blockID);
    if (i1 == 1)
    {
        world->notifyBlocksOfNeighborChange(i - 1, j, k, blockID);
    }
    else if (i1 == 2)
    {
        world->notifyBlocksOfNeighborChange(i + 1, j, k, blockID);
    }
    else if (i1 == 3)
    {
        world->notifyBlocksOfNeighborChange(i, j, k - 1, blockID);
    }
    else if (i1 == 4)
    {
        world->notifyBlocksOfNeighborChange(i, j, k + 1, blockID);
    }
    else
    {
        world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
    }
    return true;
}

void BlockLever::onBlockRemoval(World* world, int i, int j, int k)
{
    int l = world->getBlockMetadata(i, j, k);
    if ((l & 8) > 0)
    {
        world->notifyBlocksOfNeighborChange(i, j, k, blockID);
        int i1 = l & 7;
        if (i1 == 1)
        {
            world->notifyBlocksOfNeighborChange(i - 1, j, k, blockID);
        }
        else if (i1 == 2)
        {
            world->notifyBlocksOfNeighborChange(i + 1, j, k, blockID);
        }
        else if (i1 == 3)
        {
            world->notifyBlocksOfNeighborChange(i, j, k - 1, blockID);
        }
        else if (i1 == 4)
        {
            world->notifyBlocksOfNeighborChange(i, j, k + 1, blockID);
        }
        else
        {
            world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
        }
    }
    Block::onBlockRemoval(world, i, j, k);
}

bool BlockLever::isPoweringTo(World* world, int i, int j, int k, int)
{
    return (world->getBlockMetadata(i, j, k) & 8) > 0;
}

bool BlockLever::isIndirectlyPoweringTo(World* world, int i, int j, int k, int l)
{
    int i1 = world->getBlockMetadata(i, j, k);
    if ((i1 & 8) == 0)
    {
        return false;
    }
    int j1 = i1 & 7;
    if (j1 == 6 && l == 1)
    {
        return true;
    }
    if (j1 == 5 && l == 1)
    {
        return true;
    }
    if (j1 == 4 && l == 2)
    {
        return true;
    }
    if (j1 == 3 && l == 3)
    {
        return true;
    }
    if (j1 == 2 && l == 4)
    {
        return true;
    }
    return j1 == 1 && l == 5;
}

bool BlockLever::canProvidePower()
{
    return true;
}

} // namespace RevisionEngine
