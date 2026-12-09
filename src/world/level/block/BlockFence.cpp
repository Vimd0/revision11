#include "world/level/block/BlockFence.h"

#include "world/level/IBlockAccess.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/phys/AxisAlignedBB.h"

namespace RevisionEngine
{

BlockFence::BlockFence(int i, int j) : Block(i, j, Material::wood)
{
}

BlockFence::BlockFence(int i, int j, Material* material) : Block(i, j, material)
{
}

bool BlockFence::canPlaceBlockAt(World* world, int i, int j, int k)
{
    if (BetaContent::isBetaWorld(world))
    {
        if (world->getBlockId(i, j - 1, k) == blockID)
        {
            return true;
        }
        Material* below = world->getBlockMaterial(i, j - 1, k);
        if (below == nullptr || !below->isSolid())
        {
            return false;
        }
    }
    return Block::canPlaceBlockAt(world, i, j, k);
}

RevisionEngine::util::AxisAlignedBB* BlockFence::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    if (BetaContent::isBetaWorld(world))
    {
        return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool((float)i, j, (float)k, (float)i + 1.0f, (float)j + 1.5f, (float)k + 1.0f);
    }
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
    if (BetaContent::isBetaBlockAccess(iblockaccess))
    {
        // Beta's fence ray trace/selection uses the default full block bounds;
        // only the collision box is 1.5 blocks tall.
        setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
        return;
    }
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
