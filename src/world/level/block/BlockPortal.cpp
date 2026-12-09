#include "world/level/block/BlockPortal.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/entity/Entity.h"
#include "world/level/IBlockAccess.h"
#include "world/level/levelgen/PocketContent.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockPortal::BlockPortal(int i, int j) : BlockBreakable(i, j, Material::portal, false)
{
}

RevisionEngine::util::AxisAlignedBB* BlockPortal::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    return nullptr;
}

void BlockPortal::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    if (iblockaccess->getBlockId(i - 1, j, k) == blockID || iblockaccess->getBlockId(i + 1, j, k) == blockID)
    {
        float f = 0.5f;
        float f2 = 0.125f;
        setBlockBounds(0.5f - f, 0.0f, 0.5f - f2, 0.5f + f, 1.0f, 0.5f + f2);
    }
    else
    {
        float f1 = 0.125f;
        float f3 = 0.5f;
        setBlockBounds(0.5f - f1, 0.0f, 0.5f - f3, 0.5f + f1, 1.0f, 0.5f + f3);
    }
}

bool BlockPortal::isOpaqueCube()
{
    return false;
}

bool BlockPortal::renderAsNormalBlock()
{
    return false;
}

bool BlockPortal::tryToCreatePortal(World* world, int i, int j, int k)
{
    // Pocket has no Nether.
    if (PocketContent::isPocketWorld(world))
    {
        return false;
    }
    int l = 0;
    int i1 = 0;
    if (world->getBlockId(i - 1, j, k) == Block::obsidian->blockID || world->getBlockId(i + 1, j, k) == Block::obsidian->blockID)
    {
        l = 1;
    }
    if (world->getBlockId(i, j, k - 1) == Block::obsidian->blockID || world->getBlockId(i, j, k + 1) == Block::obsidian->blockID)
    {
        i1 = 1;
    }
    if (l == i1)
    {
        return false;
    }
    if (world->getBlockId(i - l, j, k - i1) == 0)
    {
        i -= l;
        k -= i1;
    }
    for (int j1 = -1; j1 <= 2; j1++)
    {
        for (int l1 = -1; l1 <= 3; l1++)
        {
            bool flag = j1 == -1 || j1 == 2 || l1 == -1 || l1 == 3;
            if ((j1 == -1 || j1 == 2) && (l1 == -1 || l1 == 3))
            {
                continue;
            }
            int j2 = world->getBlockId(i + l * j1, j + l1, k + i1 * j1);
            if (flag)
            {
                if (j2 != Block::obsidian->blockID)
                {
                    return false;
                }
                continue;
            }
            if (j2 != 0 && j2 != Block::fire->blockID)
            {
                return false;
            }
        }
    }
    world->editingBlocks = true;
    for (int k1 = 0; k1 < 2; k1++)
    {
        for (int i2 = 0; i2 < 3; i2++)
        {
            world->setBlockWithNotify(i + l * k1, j + i2, k + i1 * k1, Block::portal->blockID);
        }
    }
    world->editingBlocks = false;
    return true;
}

void BlockPortal::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    int i1 = 0;
    int j1 = 1;
    if (world->getBlockId(i - 1, j, k) == blockID || world->getBlockId(i + 1, j, k) == blockID)
    {
        i1 = 1;
        j1 = 0;
    }
    int k1;
    for (k1 = j; world->getBlockId(i, k1 - 1, k) == blockID; k1--)
    {
    }
    if (world->getBlockId(i, k1 - 1, k) != Block::obsidian->blockID)
    {
        world->setBlockWithNotify(i, j, k, 0);
        return;
    }
    int l1;
    for (l1 = 1; l1 < 4 && world->getBlockId(i, k1 + l1, k) == blockID; l1++)
    {
    }
    if (l1 != 3 || world->getBlockId(i, k1 + l1, k) != Block::obsidian->blockID)
    {
        world->setBlockWithNotify(i, j, k, 0);
        return;
    }
    bool flag = world->getBlockId(i - 1, j, k) == blockID || world->getBlockId(i + 1, j, k) == blockID;
    bool flag1 = world->getBlockId(i, j, k - 1) == blockID || world->getBlockId(i, j, k + 1) == blockID;
    if (flag && flag1)
    {
        world->setBlockWithNotify(i, j, k, 0);
        return;
    }
    if ((world->getBlockId(i + i1, j, k + j1) != Block::obsidian->blockID || world->getBlockId(i - i1, j, k - j1) != blockID) && (world->getBlockId(i - i1, j, k - j1) != Block::obsidian->blockID || world->getBlockId(i + i1, j, k + j1) != blockID))
    {
        world->setBlockWithNotify(i, j, k, 0);
        return;
    }
    else
    {
        return;
    }
}

bool BlockPortal::shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    (void)j;
    if (iblockaccess->getBlockId(i, j, k) == blockID)
    {
        return false;
    }
    bool flag = iblockaccess->getBlockId(i - 1, j, k) == blockID && iblockaccess->getBlockId(i - 2, j, k) != blockID;
    bool flag1 = iblockaccess->getBlockId(i + 1, j, k) == blockID && iblockaccess->getBlockId(i + 2, j, k) != blockID;
    bool flag2 = iblockaccess->getBlockId(i, j, k - 1) == blockID && iblockaccess->getBlockId(i, j, k - 2) != blockID;
    bool flag3 = iblockaccess->getBlockId(i, j, k + 1) == blockID && iblockaccess->getBlockId(i, j, k + 2) != blockID;
    bool flag4 = flag || flag1;
    bool flag5 = flag2 || flag3;
    if (flag4 && l == 4)
    {
        return true;
    }
    if (flag4 && l == 5)
    {
        return true;
    }
    if (flag5 && l == 2)
    {
        return true;
    }
    return flag5 && l == 3;
}

int BlockPortal::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

int BlockPortal::getRenderBlockPass()
{
    return 1;
}

void BlockPortal::onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    if (entity == nullptr)
    {
        return;
    }
    if (entity->ridingEntity == nullptr && entity->riddenByEntity == nullptr)
    {
        entity->setInPortal();
    }
}

void BlockPortal::randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    if (random.nextInt(100) == 0)
    {
        world->playSoundEffect((double)i + 0.5, (double)j + 0.5, (double)k + 0.5, "portal.portal", 0.5f, random.nextFloat() * 0.4f + 0.8f);
    }
    for (int l = 0; l < 4; l++)
    {
        double d = (float)i + random.nextFloat();
        double d1 = (float)j + random.nextFloat();
        double d2 = (float)k + random.nextFloat();
        double d3 = 0.0;
        double d4 = 0.0;
        double d5 = 0.0;
        int i1 = random.nextInt(2) * 2 - 1;
        d3 = ((double)random.nextFloat() - 0.5) * 0.5;
        d4 = ((double)random.nextFloat() - 0.5) * 0.5;
        d5 = ((double)random.nextFloat() - 0.5) * 0.5;
        if (world->getBlockId(i - 1, j, k) == blockID || world->getBlockId(i + 1, j, k) == blockID)
        {
            d2 = (double)k + 0.5 + 0.25 * (double)i1;
            d5 = random.nextFloat() * 2.0f * (float)i1;
        }
        else
        {
            d = (double)i + 0.5 + 0.25 * (double)i1;
            d3 = random.nextFloat() * 2.0f * (float)i1;
        }
        world->spawnParticle("portal", d, d1, d2, d3, d4, d5);
    }
}

} // namespace RevisionEngine
