#include "world/level/block/BlockButton.h"

#include "world/entity/projectile/EntityArrow.h"
#include "world/level/IBlockAccess.h"
#include "world/level/material/Material.h"
#include "world/phys/AxisAlignedBB.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

RevisionEngine::util::AxisAlignedBB* BlockButton::getCollisionBoundingBoxFromPool(World*, int, int, int)
{
    return nullptr;
}

BlockButton::BlockButton(int i, int j) : Block(i, j, Material::circuits), sensible(false)
{
    setTickOnLoad(true);
}

BlockButton::BlockButton(int i, int j, bool arrowSensitive) : Block(i, j, Material::circuits), sensible(arrowSensitive)
{
    setTickOnLoad(true);
}

const char* BlockButton::getClickSound() const
{
    return "random.click";
}

int BlockButton::tickRate()
{
    return sensible ? 30 : 20;
}

bool BlockButton::isOpaqueCube()
{
    return false;
}

bool BlockButton::renderAsNormalBlock()
{
    return false;
}

bool BlockButton::canProvidePower()
{
    return true;
}

void BlockButton::setBlockBoundsForItemRender()
{
    float f = 0.1875f;
    float f1 = 0.125f;
    float f2 = 0.125f;
    setBlockBounds(0.5f - f, 0.5f - f1, 0.5f - f2, 0.5f + f, 0.5f + f1, 0.5f + f2);
}

bool BlockButton::canPlaceBlockOnSide(World* world, int i, int j, int k, int l)
{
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

bool BlockButton::canPlaceBlockAt(World* world, int i, int j, int k)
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
    return world->isBlockNormalCube(i, j, k + 1);
}

void BlockButton::onBlockPlaced(World* world, int i, int j, int k, int l)
{
    int i1 = world->getBlockMetadata(i, j, k);
    int j1 = i1 & 8;
    i1 &= 7;
    if (l == 2 && world->isBlockNormalCube(i, j, k + 1))
    {
        i1 = 4;
    }
    else if (l == 3 && world->isBlockNormalCube(i, j, k - 1))
    {
        i1 = 3;
    }
    else if (l == 4 && world->isBlockNormalCube(i + 1, j, k))
    {
        i1 = 2;
    }
    else if (l == 5 && world->isBlockNormalCube(i - 1, j, k))
    {
        i1 = 1;
    }
    else
    {
        i1 = getOrientation(world, i, j, k);
    }
    world->setBlockMetadataWithNotify(i, j, k, i1 + j1);
}

int BlockButton::getOrientation(World* world, int i, int j, int k)
{
    if (world->isBlockNormalCube(i - 1, j, k))
    {
        return 1;
    }
    if (world->isBlockNormalCube(i + 1, j, k))
    {
        return 2;
    }
    if (world->isBlockNormalCube(i, j, k - 1))
    {
        return 3;
    }
    return !world->isBlockNormalCube(i, j, k + 1) ? 1 : 4;
}

void BlockButton::onNeighborBlockChange(World* world, int i, int j, int k, int)
{
    if (func_305_h(world, i, j, k))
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
        if (flag)
        {
            dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
            world->setBlockWithNotify(i, j, k, 0);
        }
    }
}

bool BlockButton::func_305_h(World* world, int i, int j, int k)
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

void BlockButton::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = iblockaccess->getBlockMetadata(i, j, k);
    int i1 = l & 7;
    bool flag = (l & 8) > 0;
    float f = 0.375f;
    float f1 = 0.625f;
    float f2 = 0.1875f;
    float f3 = 0.125f;
    if (flag)
    {
        f3 = 0.0625f;
    }
    if (i1 == 1)
    {
        setBlockBounds(0.0f, f, 0.5f - f2, f3, f1, 0.5f + f2);
    }
    else if (i1 == 2)
    {
        setBlockBounds(1.0f - f3, f, 0.5f - f2, 1.0f, f1, 0.5f + f2);
    }
    else if (i1 == 3)
    {
        setBlockBounds(0.5f - f2, f, 0.0f, 0.5f + f2, f1, f3);
    }
    else if (i1 == 4)
    {
        setBlockBounds(0.5f - f2, f, 1.0f - f3, 0.5f + f2, f1, 1.0f);
    }
}

void BlockButton::onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    blockActivated(world, i, j, k, entityplayer);
}

bool BlockButton::blockActivated(World* world, int i, int j, int k, EntityPlayer*)
{
    int l = world->getBlockMetadata(i, j, k);
    int i1 = l & 7;
    int j1 = 8 - (l & 8);
    if (j1 == 0)
    {
        return true;
    }
    world->setBlockMetadataWithNotify(i, j, k, i1 + j1);
    world->markBlocksDirty(i, j, k, i, j, k);
    world->playSoundEffect((double)i + 0.5, (double)j + 0.5, (double)k + 0.5, getClickSound(), 0.3f, 0.6f);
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
    world->scheduleBlockUpdate(i, j, k, blockID, tickRate());
    return true;
}

void BlockButton::onBlockRemoval(World* world, int i, int j, int k)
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

bool BlockButton::isPoweringTo(World* world, int i, int j, int k, int)
{
    return (world->getBlockMetadata(i, j, k) & 8) > 0;
}

bool BlockButton::isIndirectlyPoweringTo(World* world, int i, int j, int k, int l)
{
    int i1 = world->getBlockMetadata(i, j, k);
    if ((i1 & 8) == 0)
    {
        return false;
    }
    int j1 = i1 & 7;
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

void BlockButton::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random&)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    int l = world->getBlockMetadata(i, j, k);
    if ((l & 8) == 0)
    {
        return;
    }
    if (sensible)
    {
        // Java 1.5.2: wooden buttons are released by func_82535_o, which
        // keeps them pressed while arrows remain inside the button bounds.
        func_82535_o(world, i, j, k);
        return;
    }
    world->setBlockMetadataWithNotify(i, j, k, l & 7);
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
    world->playSoundEffect((double)i + 0.5, (double)j + 0.5, (double)k + 0.5, getClickSound(), 0.3f, 0.5f);
    world->markBlocksDirty(i, j, k, i, j, k);
}

void BlockButton::onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity)
{
    (void)entity;
    if (!world->multiplayerWorld && sensible)
    {
        if ((world->getBlockMetadata(i, j, k) & 8) == 0)
        {
            func_82535_o(world, i, j, k);
        }
    }
}

void BlockButton::func_82535_o(World* world, int i, int j, int k)
{
    int l = world->getBlockMetadata(i, j, k);
    int i1 = l & 7;
    bool flag = (l & 8) != 0;
    setBlockBoundsBasedOnState(world, i, j, k);
    std::vector<Entity*>& list = world->getEntitiesWithinAABB<EntityArrow>(util::AxisAlignedBB::getBoundingBoxFromPool((double)i + minX, (double)j + minY, (double)k + minZ, (double)i + maxX, (double)j + maxY, (double)k + maxZ));
    bool flag1 = !list.empty();

    if (flag1 && !flag)
    {
        world->setBlockMetadataWithNotify(i, j, k, i1 | 8);
        func_82536_d(world, i, j, k, i1);
        world->markBlocksDirty(i, j, k, i, j, k);
        world->playSoundEffect((double)i + 0.5, (double)j + 0.5, (double)k + 0.5, getClickSound(), 0.3f, 0.6f);
    }

    if (!flag1 && flag)
    {
        world->setBlockMetadataWithNotify(i, j, k, i1);
        func_82536_d(world, i, j, k, i1);
        world->markBlocksDirty(i, j, k, i, j, k);
        world->playSoundEffect((double)i + 0.5, (double)j + 0.5, (double)k + 0.5, getClickSound(), 0.3f, 0.5f);
    }

    if (flag1)
    {
        world->scheduleBlockUpdate(i, j, k, blockID, tickRate());
    }
}

void BlockButton::func_82536_d(World* world, int i, int j, int k, int l)
{
    world->notifyBlocksOfNeighborChange(i, j, k, blockID);
    if (l == 1)
    {
        world->notifyBlocksOfNeighborChange(i - 1, j, k, blockID);
    }
    else if (l == 2)
    {
        world->notifyBlocksOfNeighborChange(i + 1, j, k, blockID);
    }
    else if (l == 3)
    {
        world->notifyBlocksOfNeighborChange(i, j, k - 1, blockID);
    }
    else if (l == 4)
    {
        world->notifyBlocksOfNeighborChange(i, j, k + 1, blockID);
    }
    else
    {
        world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
    }
}

} // namespace RevisionEngine
