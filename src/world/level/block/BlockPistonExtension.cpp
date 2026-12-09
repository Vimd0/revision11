#include "world/level/block/BlockPistonExtension.h"

#include "world/level/block/BlockPistonBase.h"
#include "world/Facing.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockPistonExtension::BlockPistonExtension(int i, int j) : Block(i, j, Material::piston), field_31053_a(-1)
{
    setStepSound(soundStoneFootstep);
    setHardness(0.5f);
}

void BlockPistonExtension::func_31052_a_(int i)
{
    field_31053_a = i;
}

void BlockPistonExtension::func_31051_a()
{
    field_31053_a = -1;
}

int BlockPistonExtension::getBlockTextureFromSideAndMetadata(int i, int j)
{
    int k = func_31050_c(j);
    if (i == k)
    {
        if (field_31053_a >= 0)
        {
            return field_31053_a;
        }
        if ((j & 8) != 0)
        {
            return blockIndexInTexture - 1;
        }
        else
        {
            return blockIndexInTexture;
        }
    }
    return i != Facing::field_31057_a[k] ? 108 : 107;
}

int BlockPistonExtension::getRenderType()
{
    return 17;
}

bool BlockPistonExtension::isOpaqueCube()
{
    return false;
}

bool BlockPistonExtension::renderAsNormalBlock()
{
    return false;
}

int BlockPistonExtension::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

void BlockPistonExtension::onBlockRemoval(World* world, int i, int j, int k)
{
    Block::onBlockRemoval(world, i, j, k);
    int l = world->getBlockMetadata(i, j, k);
    int j1 = Facing::field_31057_a[func_31050_c(l)];
    i += Facing::offsetsXForSide[j1];
    j += Facing::offsetsYForSide[j1];
    k += Facing::offsetsZForSide[j1];
    int k1 = world->getBlockId(i, j, k);
    if (k1 == Block::pistonBase->blockID || k1 == Block::pistonStickyBase->blockID)
    {
        int i1 = world->getBlockMetadata(i, j, k);
        if (BlockPistonBase::isExtended(i1))
        {
            Block::blocksList[k1]->dropBlockAsItem(world, i, j, k, i1, 0);
            world->setBlockWithNotify(i, j, k, 0);
        }
    }
}

bool BlockPistonExtension::canPlaceBlockAt(World* world, int i, int j, int k)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    return false;
}

bool BlockPistonExtension::canPlaceBlockOnSide(World* world, int i, int j, int k, int l)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    return false;
}

void BlockPistonExtension::getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist)
{
    int l = world->getBlockMetadata(i, j, k);
    switch (func_31050_c(l))
    {
        case 0:
            setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.25f, 1.0f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            setBlockBounds(0.375f, 0.25f, 0.375f, 0.625f, 1.0f, 0.625f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            break;
        case 1:
            setBlockBounds(0.0f, 0.75f, 0.0f, 1.0f, 1.0f, 1.0f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            setBlockBounds(0.375f, 0.0f, 0.375f, 0.625f, 0.75f, 0.625f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            break;
        case 2:
            setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.25f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            setBlockBounds(0.25f, 0.375f, 0.25f, 0.75f, 0.625f, 1.0f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            break;
        case 3:
            setBlockBounds(0.0f, 0.0f, 0.75f, 1.0f, 1.0f, 1.0f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            setBlockBounds(0.25f, 0.375f, 0.0f, 0.75f, 0.625f, 0.75f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            break;
        case 4:
            setBlockBounds(0.0f, 0.0f, 0.0f, 0.25f, 1.0f, 1.0f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            setBlockBounds(0.375f, 0.25f, 0.25f, 0.625f, 0.75f, 1.0f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            break;
        case 5:
            setBlockBounds(0.75f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            setBlockBounds(0.0f, 0.375f, 0.25f, 0.75f, 0.625f, 0.75f);
            Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
            break;
    }
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
}

void BlockPistonExtension::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = iblockaccess->getBlockMetadata(i, j, k);
    switch (func_31050_c(l))
    {
        case 0:
            setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.25f, 1.0f);
            break;
        case 1:
            setBlockBounds(0.0f, 0.75f, 0.0f, 1.0f, 1.0f, 1.0f);
            break;
        case 2:
            setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.25f);
            break;
        case 3:
            setBlockBounds(0.0f, 0.0f, 0.75f, 1.0f, 1.0f, 1.0f);
            break;
        case 4:
            setBlockBounds(0.0f, 0.0f, 0.0f, 0.25f, 1.0f, 1.0f);
            break;
        case 5:
            setBlockBounds(0.75f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
            break;
    }
}

void BlockPistonExtension::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    int i1 = func_31050_c(world->getBlockMetadata(i, j, k));
    int j1 = world->getBlockId(i - Facing::offsetsXForSide[i1], j - Facing::offsetsYForSide[i1], k - Facing::offsetsZForSide[i1]);
    if (j1 != Block::pistonBase->blockID && j1 != Block::pistonStickyBase->blockID)
    {
        world->setBlockWithNotify(i, j, k, 0);
    }
    else
    {
        Block::blocksList[j1]->onNeighborBlockChange(world, i - Facing::offsetsXForSide[i1], j - Facing::offsetsYForSide[i1], k - Facing::offsetsZForSide[i1], l);
    }
}

int BlockPistonExtension::func_31050_c(int i)
{
    return i & 7;
}

} // namespace RevisionEngine