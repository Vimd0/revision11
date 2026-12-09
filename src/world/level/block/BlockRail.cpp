#include "world/level/block/BlockRail.h"

#include "world/level/material/Material.h"
#include "world/level/block/RailLogic.h"
#include "world/level/World.h"

namespace RevisionEngine
{

bool BlockRail::isRailBlock(int i)
{
    return i == Block::rail->blockID || i == Block::railPowered->blockID || i == Block::railDetector->blockID;
}

bool BlockRail::isRailBlockAt(World* world, int i, int j, int k)
{
    int l = world->getBlockId(i, j, k);
    return l == Block::rail->blockID || l == Block::railPowered->blockID || l == Block::railDetector->blockID;
}

BlockRail::BlockRail(int i, int j, bool flag) : Block(i, j, Material::circuits), isPowered(flag)
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.125f, 1.0f);
}

bool BlockRail::getIsPowered()
{
    return isPowered;
}

bool BlockRail::isOpaqueCube()
{
    return false;
}

int BlockRail::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)i;
    if (isPowered)
    {
        if (blockID == Block::railPowered->blockID && (j & 8) == 0)
        {
            return blockIndexInTexture - 16;
        }
    }
    else if (j >= 6)
    {
        return blockIndexInTexture - 16;
    }
    return blockIndexInTexture;
}

bool BlockRail::renderAsNormalBlock()
{
    return false;
}

int BlockRail::getRenderType()
{
    return 9;
}

int BlockRail::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 1;
}

int BlockRail::getMobilityFlag()
{
    return 0;
}

bool BlockRail::isPoweredBlockRail(BlockRail* blockrail)
{
    return blockrail->isPowered;
}

RevisionEngine::util::AxisAlignedBB* BlockRail::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    return nullptr;
}

RevisionEngine::util::MovingObjectPosition* BlockRail::collisionRayTrace(World* world, int i, int j, int k, RevisionEngine::util::Vec3D* vec3d, RevisionEngine::util::Vec3D* vec3d1)
{
    setBlockBoundsBasedOnState(world, i, j, k);
    return Block::collisionRayTrace(world, i, j, k, vec3d, vec3d1);
}

void BlockRail::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = iblockaccess->getBlockMetadata(i, j, k);
    if (l >= 2 && l <= 5)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.625f, 1.0f);
    }
    else
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.125f, 1.0f);
    }
}

bool BlockRail::canPlaceBlockAt(World* world, int i, int j, int k)
{
    return world->isBlockNormalCube(i, j - 1, k);
}

void BlockRail::onBlockAdded(World* world, int i, int j, int k)
{
    if (!world->multiplayerWorld)
    {
        refreshTrackShape(world, i, j, k, true);
        if (blockID == Block::railPowered->blockID)
        {
            onNeighborBlockChange(world, i, j, k, blockID);
        }
    }
}

void BlockRail::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    int i1 = world->getBlockMetadata(i, j, k);
    int j1 = i1;
    if (isPowered)
    {
        j1 &= 7;
    }
    bool flag = false;
    if (!world->isBlockNormalCube(i, j - 1, k))
    {
        flag = true;
    }
    if (j1 == 2 && !world->isBlockNormalCube(i + 1, j, k))
    {
        flag = true;
    }
    if (j1 == 3 && !world->isBlockNormalCube(i - 1, j, k))
    {
        flag = true;
    }
    if (j1 == 4 && !world->isBlockNormalCube(i, j, k - 1))
    {
        flag = true;
    }
    if (j1 == 5 && !world->isBlockNormalCube(i, j, k + 1))
    {
        flag = true;
    }
    if (flag)
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
    }
    else if (blockID == Block::railPowered->blockID)
    {
        bool flag1 = world->isBlockIndirectlyGettingPowered(i, j, k) || world->isBlockIndirectlyGettingPowered(i, j + 1, k);
        flag1 = flag1 || isNeighborRailPowered(world, i, j, k, i1, true, 0) || isNeighborRailPowered(world, i, j, k, i1, false, 0);
        bool flag2 = false;
        if (flag1 && (i1 & 8) == 0)
        {
            world->setBlockMetadataWithNotify(i, j, k, j1 | 8);
            flag2 = true;
        }
        else if (!flag1 && (i1 & 8) != 0)
        {
            world->setBlockMetadataWithNotify(i, j, k, j1);
            flag2 = true;
        }
        if (flag2)
        {
            world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
            if (j1 == 2 || j1 == 3 || j1 == 4 || j1 == 5)
            {
                world->notifyBlocksOfNeighborChange(i, j + 1, k, blockID);
            }
        }
    }
    else if (l > 0 && Block::blocksList[l]->canProvidePower() && !isPowered && RailLogic::getNAdjacentTracks(new RailLogic(this, world, i, j, k)) == 3)
    {
        refreshTrackShape(world, i, j, k, false);
    }
}

void BlockRail::refreshTrackShape(World* world, int i, int j, int k, bool flag)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    else
    {
        (new RailLogic(this, world, i, j, k))->refreshTrackShape(world->isBlockIndirectlyGettingPowered(i, j, k), flag);
        return;
    }
}

bool BlockRail::isNeighborRailPowered(World* world, int i, int j, int k, int l, bool flag, int i1)
{
    if (i1 >= 8)
    {
        return false;
    }
    int j1 = l & 7;
    bool flag1 = true;
    switch (j1)
    {
        case 0:
            if (flag)
            {
                k++;
            }
            else
            {
                k--;
            }
            break;
        case 1:
            if (flag)
            {
                i--;
            }
            else
            {
                i++;
            }
            break;
        case 2:
            if (flag)
            {
                i--;
            }
            else
            {
                i++;
                j++;
                flag1 = false;
            }
            j1 = 1;
            break;
        case 3:
            if (flag)
            {
                i--;
                j++;
                flag1 = false;
            }
            else
            {
                i++;
            }
            j1 = 1;
            break;
        case 4:
            if (flag)
            {
                k++;
            }
            else
            {
                k--;
                j++;
                flag1 = false;
            }
            j1 = 0;
            break;
        case 5:
            if (flag)
            {
                k++;
                j++;
                flag1 = false;
            }
            else
            {
                k--;
            }
            j1 = 0;
            break;
    }
    if (isRailPassingPower(world, i, j, k, flag, i1, j1))
    {
        return true;
    }
    return flag1 && isRailPassingPower(world, i, j - 1, k, flag, i1, j1);
}

bool BlockRail::isRailPassingPower(World* world, int i, int j, int k, bool flag, int l, int i1)
{
    int j1 = world->getBlockId(i, j, k);
    if (j1 == Block::railPowered->blockID)
    {
        int k1 = world->getBlockMetadata(i, j, k);
        int l1 = k1 & 7;
        if (i1 == 1 && (l1 == 0 || l1 == 4 || l1 == 5))
        {
            return false;
        }
        if (i1 == 0 && (l1 == 1 || l1 == 2 || l1 == 3))
        {
            return false;
        }
        if ((k1 & 8) != 0)
        {
            if (world->isBlockIndirectlyGettingPowered(i, j, k) || world->isBlockIndirectlyGettingPowered(i, j + 1, k))
            {
                return true;
            }
            else
            {
                return isNeighborRailPowered(world, i, j, k, k1, flag, l + 1);
            }
        }
    }
    return false;
}

} // namespace RevisionEngine
