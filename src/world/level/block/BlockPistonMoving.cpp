#include "world/level/block/BlockPistonMoving.h"

#include "world/level/block/Block.h"
#include "world/Facing.h"
#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntity.h"
#include "world/level/block/entity/TileEntityPiston.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockPistonMoving::BlockPistonMoving(int i) : BlockContainer(i, Material::piston)
{
    setHardness(-1.0f);
}

int BlockPistonMoving::getRenderType()
{
    return -1;
}

bool BlockPistonMoving::isOpaqueCube()
{
    return false;
}

bool BlockPistonMoving::renderAsNormalBlock()
{
    return false;
}

int BlockPistonMoving::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return 0;
}

RevisionEngine::util::AxisAlignedBB* BlockPistonMoving::getAxisAlignedBB(World* world, int i, int j, int k, int l, float f, int i1)
{
    if (l == 0 || l == blockID)
    {
        return nullptr;
    }
    RevisionEngine::util::AxisAlignedBB* axisalignedbb = Block::blocksList[l]->getCollisionBoundingBoxFromPool(world, i, j, k);
    if (axisalignedbb == nullptr)
    {
        return nullptr;
    }
    else
    {
        axisalignedbb->minX -= static_cast<float>(Facing::offsetsXForSide[i1]) * f;
        axisalignedbb->maxX -= static_cast<float>(Facing::offsetsXForSide[i1]) * f;
        axisalignedbb->minY -= static_cast<float>(Facing::offsetsYForSide[i1]) * f;
        axisalignedbb->maxY -= static_cast<float>(Facing::offsetsYForSide[i1]) * f;
        axisalignedbb->minZ -= static_cast<float>(Facing::offsetsZForSide[i1]) * f;
        axisalignedbb->maxZ -= static_cast<float>(Facing::offsetsZForSide[i1]) * f;
        return axisalignedbb;
    }
}

TileEntity* BlockPistonMoving::getBlockEntity()
{
    return nullptr;
}

void BlockPistonMoving::onBlockAdded(World* world, int i, int j, int k)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
}

void BlockPistonMoving::onBlockRemoval(World* world, int i, int j, int k)
{
    TileEntity* tileentity = world->getBlockTileEntity(i, j, k);
    if (tileentity != nullptr && dynamic_cast<TileEntityPiston*>(tileentity) != nullptr)
    {
        ((TileEntityPiston*)tileentity)->clearPistonTileEntity();
    }
    else
    {
        BlockContainer::onBlockRemoval(world, i, j, k);
    }
}

bool BlockPistonMoving::canPlaceBlockAt(World* world, int i, int j, int k)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    return false;
}

bool BlockPistonMoving::canPlaceBlockOnSide(World* world, int i, int j, int k, int l)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    return false;
}

bool BlockPistonMoving::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    (void)entityplayer;
    if (!world->multiplayerWorld && world->getBlockTileEntity(i, j, k) == nullptr)
    {
        world->setBlockWithNotify(i, j, k, 0);
        return true;
    }
    else
    {
        return false;
    }
}

void BlockPistonMoving::dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1)
{
    (void)l;
    (void)f;
    (void)i1;
    if (world->multiplayerWorld)
    {
        return;
    }
    TileEntityPiston* tileentitypiston = getTileEntityAtLocation(world, i, j, k);
    if (tileentitypiston == nullptr)
    {
        return;
    }
    else
    {
        Block::blocksList[tileentitypiston->getStoredBlockID()]->dropBlockAsItem(world, i, j, k, tileentitypiston->getBlockMetadata(), 0);
    }
}

void BlockPistonMoving::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    if (!world->multiplayerWorld)
    {
        if (world->getBlockTileEntity(i, j, k) != nullptr)
        {
        }
    }
}

TileEntity* BlockPistonMoving::getNewTileEntity(int i, int j, int k, bool flag, bool flag1)
{
    return new TileEntityPiston(i, j, k, flag, flag1);
}

RevisionEngine::util::AxisAlignedBB* BlockPistonMoving::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    TileEntityPiston* tileentitypiston = getTileEntityAtLocation(world, i, j, k);
    if (tileentitypiston == nullptr)
    {
        return nullptr;
    }
    float f = tileentitypiston->func_31008_a(0.0f);
    if (tileentitypiston->isExtending())
    {
        f = 1.0f - f;
    }
    return getAxisAlignedBB(world, i, j, k, tileentitypiston->getStoredBlockID(), f, tileentitypiston->getPistonOrientation());
}

void BlockPistonMoving::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    TileEntityPiston* tileentitypiston = getTileEntityAtLocation(iblockaccess, i, j, k);
    if (tileentitypiston != nullptr)
    {
        Block* block = Block::blocksList[tileentitypiston->getStoredBlockID()];
        if (block == nullptr || block == this)
        {
            return;
        }
        block->setBlockBoundsBasedOnState(iblockaccess, i, j, k);
        float f = tileentitypiston->func_31008_a(0.0f);
        if (tileentitypiston->isExtending())
        {
            f = 1.0f - f;
        }
        int l = tileentitypiston->getPistonOrientation();
        minX = block->minX - (double)((float)Facing::offsetsXForSide[l] * f);
        minY = block->minY - (double)((float)Facing::offsetsYForSide[l] * f);
        minZ = block->minZ - (double)((float)Facing::offsetsZForSide[l] * f);
        maxX = block->maxX - (double)((float)Facing::offsetsXForSide[l] * f);
        maxY = block->maxY - (double)((float)Facing::offsetsYForSide[l] * f);
        maxZ = block->maxZ - (double)((float)Facing::offsetsZForSide[l] * f);
    }
}

TileEntityPiston* BlockPistonMoving::getTileEntityAtLocation(IBlockAccess* iblockaccess, int i, int j, int k)
{
    TileEntity* tileentity = iblockaccess->getBlockTileEntity(i, j, k);
    if (tileentity != nullptr && dynamic_cast<TileEntityPiston*>(tileentity) != nullptr)
    {
        return (TileEntityPiston*)tileentity;
    }
    else
    {
        return nullptr;
    }
}

} // namespace RevisionEngine