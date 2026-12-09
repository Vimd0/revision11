#include "world/level/block/BlockFenceGate.h"

#include "world/level/block/Block.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

BlockFenceGate::BlockFenceGate(int i, int j) : Block(i, j, Material::wood)
{
}

bool BlockFenceGate::canPlaceBlockAt(World* world, int i, int j, int k)
{
    (void)i;
    (void)k;
    if (!world->getBlockMaterial(i, j - 1, k)->isSolid())
    {
        return false;
    }
    else
    {
        return Block::canPlaceBlockAt(world, i, j, k);
    }
}

RevisionEngine::util::AxisAlignedBB* BlockFenceGate::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    int l = world->getBlockMetadata(i, j, k);
    if (isFenceGateOpen(l))
    {
        return nullptr;
    }
    if (l == 2 || l == 0)
    {
        return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(i, j, (float)k + 0.375f, i + 1, (float)j + 1.5f, (float)k + 0.625f);
    }
    else
    {
        return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool((float)i + 0.375f, j, k, (float)i + 0.625f, (float)j + 1.5f, k + 1);
    }
}

void BlockFenceGate::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = func_35290_f(iblockaccess->getBlockMetadata(i, j, k));
    if (l == 2 || l == 0)
    {
        setBlockBounds(0.0f, 0.0f, 0.375f, 1.0f, 1.0f, 0.625f);
    }
    else
    {
        setBlockBounds(0.375f, 0.0f, 0.0f, 0.625f, 1.0f, 1.0f);
    }
}

bool BlockFenceGate::isOpaqueCube()
{
    return false;
}

bool BlockFenceGate::renderAsNormalBlock()
{
    return false;
}

bool BlockFenceGate::shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    (void)iblockaccess;
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    return true;
}

int BlockFenceGate::getRenderType()
{
    return 21;
}

void BlockFenceGate::onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving)
{
    int l = (RevisionEngine::util::MathHelper::floor_double((double)((entityliving->rotationYaw * 4.0f) / 360.0f) + 0.5) & 3) % 4;
    world->setBlockMetadataWithNotify(i, j, k, l);
}

bool BlockFenceGate::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    int l = world->getBlockMetadata(i, j, k);
    if (isFenceGateOpen(l))
    {
        world->setBlockMetadataWithNotify(i, j, k, l & -5);
    }
    else
    {
        int i1 = (RevisionEngine::util::MathHelper::floor_double((double)((entityplayer->rotationYaw * 4.0f) / 360.0f) + 0.5) & 3) % 4;
        int j1 = func_35290_f(l);
        if (j1 == (i1 + 2) % 4)
        {
            l = i1;
        }
        world->setBlockMetadataWithNotify(i, j, k, l | 4);
    }
    world->playAuxSFXAtEntity(entityplayer, 1003, i, j, k, 0);
    return true;
}

void BlockFenceGate::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    if (world->multiplayerWorld)
    {
        return;
    }
    int i1 = world->getBlockMetadata(i, j, k);
    bool flag = world->isBlockIndirectlyGettingPowered(i, j, k);
    if (flag || l > 0 && Block::blocksList[l]->canProvidePower() || l == 0)
    {
        if (flag && !isFenceGateOpen(i1))
        {
            world->setBlockMetadataWithNotify(i, j, k, i1 | 4);
            world->playAuxSFXAtEntity(nullptr, 1003, i, j, k, 0);
        }
        else if (!flag && isFenceGateOpen(i1))
        {
            world->setBlockMetadataWithNotify(i, j, k, i1 & -5);
            world->playAuxSFXAtEntity(nullptr, 1003, i, j, k, 0);
        }
    }
}

bool BlockFenceGate::isFenceGateOpen(int i)
{
    return (i & 4) != 0;
}

int BlockFenceGate::func_35290_f(int i)
{
    return i & 3;
}

} // namespace RevisionEngine
