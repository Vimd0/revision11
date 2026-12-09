#include "world/level/block/BlockPane.h"

#include "world/level/IBlockAccess.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"

namespace RevisionEngine
{

BlockPane::BlockPane(int i, int j, int k, Material* material, bool flag) : Block(i, j, material), sideTextureIndex(k), canDropItself(flag)
{
}

int BlockPane::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    if (!canDropItself)
    {
        return 0;
    }
    else
    {
        return Block::idDropped(i, random, j);
    }
}

bool BlockPane::isOpaqueCube()
{
    return false;
}

bool BlockPane::renderAsNormalBlock()
{
    return false;
}

int BlockPane::getRenderType()
{
    return 18;
}

bool BlockPane::shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    int i1 = iblockaccess->getBlockId(i, j, k);
    if (i1 == blockID)
    {
        return false;
    }
    else
    {
        return Block::shouldSideBeRendered(iblockaccess, i, j, k, l);
    }
}

void BlockPane::getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist)
{
    bool flag = func_35298_d(world->getBlockId(i, j, k - 1));
    bool flag1 = func_35298_d(world->getBlockId(i, j, k + 1));
    bool flag2 = func_35298_d(world->getBlockId(i - 1, j, k));
    bool flag3 = func_35298_d(world->getBlockId(i + 1, j, k));
    if (flag2 && flag3 || !flag2 && !flag3 && !flag && !flag1)
    {
        setBlockBounds(0.0f, 0.0f, 0.4375f, 1.0f, 1.0f, 0.5625f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    }
    else if (flag2 && !flag3)
    {
        setBlockBounds(0.0f, 0.0f, 0.4375f, 0.5f, 1.0f, 0.5625f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    }
    else if (!flag2 && flag3)
    {
        setBlockBounds(0.5f, 0.0f, 0.4375f, 1.0f, 1.0f, 0.5625f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    }
    if (flag && flag1 || !flag2 && !flag3 && !flag && !flag1)
    {
        setBlockBounds(0.4375f, 0.0f, 0.0f, 0.5625f, 1.0f, 1.0f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    }
    else if (flag && !flag1)
    {
        setBlockBounds(0.4375f, 0.0f, 0.0f, 0.5625f, 1.0f, 0.5f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    }
    else if (!flag && flag1)
    {
        setBlockBounds(0.4375f, 0.0f, 0.5f, 0.5625f, 1.0f, 1.0f);
        Block::getCollidingBoundingBoxes(world, i, j, k, axisalignedbb, arraylist);
    }
}

void BlockPane::setBlockBoundsForItemRender()
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
}

void BlockPane::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    float f = 0.4375f;
    float f1 = 0.5625f;
    float f2 = 0.4375f;
    float f3 = 0.5625f;
    bool flag = func_35298_d(iblockaccess->getBlockId(i, j, k - 1));
    bool flag1 = func_35298_d(iblockaccess->getBlockId(i, j, k + 1));
    bool flag2 = func_35298_d(iblockaccess->getBlockId(i - 1, j, k));
    bool flag3 = func_35298_d(iblockaccess->getBlockId(i + 1, j, k));
    if (flag2 && flag3 || !flag2 && !flag3 && !flag && !flag1)
    {
        f = 0.0f;
        f1 = 1.0f;
    }
    else if (flag2 && !flag3)
    {
        f = 0.0f;
    }
    else if (!flag2 && flag3)
    {
        f1 = 1.0f;
    }
    if (flag && flag1 || !flag2 && !flag3 && !flag && !flag1)
    {
        f2 = 0.0f;
        f3 = 1.0f;
    }
    else if (flag && !flag1)
    {
        f2 = 0.0f;
    }
    else if (!flag && flag1)
    {
        f3 = 1.0f;
    }
    setBlockBounds(f, 0.0f, f2, f1, 1.0f, f3);
}

int BlockPane::getSideTextureIndex()
{
    return sideTextureIndex;
}

bool BlockPane::func_35298_d(int i)
{
    return Block::opaqueCubeLookup[i] || i == blockID || i == Block::glass->blockID;
}

} // namespace RevisionEngine
