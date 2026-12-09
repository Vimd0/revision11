#include "world/level/block/BlockStairs.h"

#include "world/level/block/Block.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

BlockStairs::BlockStairs(int i, Block* block) : Block(i, block->blockIndexInTexture, block->blockMaterial), modelBlock(block), modelBlockMetadata(0)
{
    setHardness(block->blockHardness);
    setResistance(block->blockResistance / 3.0f);
    setStepSound(block->stepSound);
    setLightOpacity(255);
}

BlockStairs::BlockStairs(int i, Block* block, int metadata) : Block(i, block->blockIndexInTexture, block->blockMaterial), modelBlock(block), modelBlockMetadata(metadata)
{
    setHardness(block->blockHardness);
    setResistance(block->blockResistance / 3.0f);
    setStepSound(block->stepSound);
    setLightOpacity(255);
}

bool BlockStairs::isOpaqueCube()
{
    return false;
}

bool BlockStairs::renderAsNormalBlock()
{
    return false;
}

int BlockStairs::getRenderType()
{
    return 10;
}

int BlockStairs::getRenderBlockPass()
{
    return modelBlock->getRenderBlockPass();
}

int BlockStairs::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)j;
    return modelBlock->getBlockTextureFromSideAndMetadata(i, modelBlockMetadata);
}

int BlockStairs::getBlockTextureFromSide(int i)
{
    return modelBlock->getBlockTextureFromSideAndMetadata(i, modelBlockMetadata);
}

int BlockStairs::tickRate()
{
    return modelBlock->tickRate();
}

bool BlockStairs::isCollidable()
{
    return modelBlock->isCollidable();
}

bool BlockStairs::canCollideCheck(int i, bool flag)
{
    return modelBlock->canCollideCheck(i, flag);
}

int BlockStairs::getMixedBrightnessForBlock(IBlockAccess* iblockaccess, int i, int j, int k)
{
    return modelBlock->getMixedBrightnessForBlock(iblockaccess, i, j, k);
}

float BlockStairs::getBlockBrightness(IBlockAccess* iblockaccess, int i, int j, int k)
{
    return modelBlock->getBlockBrightness(iblockaccess, i, j, k);
}

void BlockStairs::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    (void)iblockaccess;
    (void)i;
    (void)j;
    (void)k;
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
}

RevisionEngine::util::AxisAlignedBB* BlockStairs::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    return Block::getCollisionBoundingBoxFromPool(world, i, j, k);
}

bool BlockStairs::shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    return Block::shouldSideBeRendered(iblockaccess, i, j, k, l);
}

void BlockStairs::getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist)
{
    int l = world->getBlockMetadata(i, j, k);
    if (l == 0)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 1.0f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
        setBlockBounds(0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    }
    else if (l == 1)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, 0.5f, 1.0f, 1.0f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
        setBlockBounds(0.5f, 0.0f, 0.0f, 1.0f, 0.5f, 1.0f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    }
    else if (l == 2)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 0.5f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
        setBlockBounds(0.0f, 0.0f, 0.5f, 1.0f, 1.0f, 1.0f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    }
    else if (l == 3)
    {
        setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.5f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
        setBlockBounds(0.0f, 0.0f, 0.5f, 1.0f, 0.5f, 1.0f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    }
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
}

void BlockStairs::randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    modelBlock->randomDisplayTick(world, i, j, k, random);
}

void BlockStairs::onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    modelBlock->onBlockClicked(world, i, j, k, entityplayer);
}

void BlockStairs::onBlockDestroyedByPlayer(World* world, int i, int j, int k, int l)
{
    modelBlock->onBlockDestroyedByPlayer(world, i, j, k, l);
}

float BlockStairs::getExplosionResistance(Entity* entity)
{
    return modelBlock->getExplosionResistance(entity);
}

RevisionEngine::util::AxisAlignedBB* BlockStairs::getSelectedBoundingBoxFromPool(World* world, int i, int j, int k)
{
    return modelBlock->getSelectedBoundingBoxFromPool(world, i, j, k);
}

void BlockStairs::velocityToAddToEntity(World* world, int i, int j, int k, Entity* entity, RevisionEngine::util::Vec3D* vec3d)
{
    modelBlock->velocityToAddToEntity(world, i, j, k, entity, vec3d);
}

bool BlockStairs::canPlaceBlockAt(World* world, int i, int j, int k)
{
    return modelBlock->canPlaceBlockAt(world, i, j, k);
}

void BlockStairs::onBlockAdded(World* world, int i, int j, int k)
{
    onNeighborBlockChange(world, i, j, k, 0);
    modelBlock->onBlockAdded(world, i, j, k);
}

void BlockStairs::onBlockRemoval(World* world, int i, int j, int k)
{
    modelBlock->onBlockRemoval(world, i, j, k);
}

void BlockStairs::onEntityWalking(World* world, int i, int j, int k, Entity* entity)
{
    modelBlock->onEntityWalking(world, i, j, k, entity);
}

void BlockStairs::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    modelBlock->updateTick(world, i, j, k, random);
}

bool BlockStairs::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    return modelBlock->blockActivated(world, i, j, k, entityplayer);
}

void BlockStairs::onBlockDestroyedByExplosion(World* world, int i, int j, int k)
{
    modelBlock->onBlockDestroyedByExplosion(world, i, j, k);
}

void BlockStairs::onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving)
{
    int l = RevisionEngine::util::MathHelper::floor_double((double)((entityliving->rotationYaw * 4.0f) / 360.0f) + 0.5) & 3;
    if (l == 0)
    {
        world->setBlockMetadataWithNotify(i, j, k, 2);
    }
    if (l == 1)
    {
        world->setBlockMetadataWithNotify(i, j, k, 1);
    }
    if (l == 2)
    {
        world->setBlockMetadataWithNotify(i, j, k, 3);
    }
    if (l == 3)
    {
        world->setBlockMetadataWithNotify(i, j, k, 0);
    }
}

} // namespace RevisionEngine
