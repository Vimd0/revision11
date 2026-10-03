#include "block/BlockFence.h"

#include "world/IBlockAccess.h"
#include "block/Material.h"
#include "world/World.h"
#include "util/AxisAlignedBB.h"

namespace RevisionEngine
{

BlockFence::BlockFence(int i, int j) : Block(i, j, Material::wood)
{
}

BlockFence::BlockFence(int i, int j, Material* material) : Block(i, j, material)
{
}

RevisionEngine::util::AxisAlignedBB* BlockFence::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    bool flag = isFenceAt(world, i, j, k - 1);
    bool flag1 = isFenceAt(world, i, j, k + 1);
    bool flag2 = isFenceAt(world, i - 1, j, k);
    bool flag3 = isFenceAt(world, i + 1, j, k);
    float f = 0.375f;
    float f1 = 0.625f;
    float f2 = 0.375f;
    float f3 = 0.625f;
    if (flag)
    {
        f2 = 0.0f;
    }
    if (flag1)
    {
        f3 = 1.0f;
    }
    if (flag2)
    {
        f = 0.0f;
    }
    if (flag3)
    {
        f1 = 1.0f;
    }
    return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool((float)i + f, j, (float)k + f2, (float)i + f1, (float)j + 1.5f, (float)k + f3);
}

void BlockFence::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    bool flag = isFenceAt(iblockaccess, i, j, k - 1);
    bool flag1 = isFenceAt(iblockaccess, i, j, k + 1);
    bool flag2 = isFenceAt(iblockaccess, i - 1, j, k);
    bool flag3 = isFenceAt(iblockaccess, i + 1, j, k);
    float f = 0.375f;
    float f1 = 0.625f;
    float f2 = 0.375f;
    float f3 = 0.625f;
    if (flag)
    {
        f2 = 0.0f;
    }
    if (flag1)
    {
        f3 = 1.0f;
    }
    if (flag2)
    {
        f = 0.0f;
    }
    if (flag3)
    {
        f1 = 1.0f;
    }
    setBlockBounds(f, 0.0f, f2, f1, 1.0f, f3);
}

bool BlockFence::isOpaqueCube()
{
    return false;
}

bool BlockFence::renderAsNormalBlock()
{
    return false;
}

int BlockFence::getRenderType()
{
    return 11;
}

bool BlockFence::isFenceAt(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = iblockaccess->getBlockId(i, j, k);
    if (l == blockID || l == Block::fenceGate->blockID)
    {
        return true;
    }
    Block* block = Block::blocksList[l];
    if (block != nullptr && block->blockMaterial->getIsOpaque() && block->renderAsNormalBlock())
    {
        return block->blockMaterial != Material::pumpkin;
    }
    else
    {
        return false;
    }
}

bool BlockFence::shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    (void)iblockaccess;
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    return true;
}

} // namespace RevisionEngine
