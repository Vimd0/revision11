#include "world/level/block/BlockEndPortal.h"

#include <vector>

#include "world/entity/Entity.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/IBlockAccess.h"
#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntityEndPortal.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/Random.h"

namespace RevisionEngine
{

bool BlockEndPortal::bossDefeated = false;

BlockEndPortal::BlockEndPortal(int i, Material* material) : BlockContainer(i, 0, material)
{
    setLightValue(1.0f);
}

void BlockEndPortal::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    (void)iblockaccess;
    (void)i;
    (void)j;
    (void)k;
    float f = 0.0625f;
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, f, 1.0f);
}

bool BlockEndPortal::shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    if (l != 0)
    {
        return false;
    }
    else
    {
        return BlockContainer::shouldSideBeRendered(iblockaccess, i, j, k, l);
    }
}

void BlockEndPortal::getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    (void)axisalignedbb;
    (void)arraylist;
}

bool BlockEndPortal::isOpaqueCube()
{
    return false;
}

bool BlockEndPortal::renderAsNormalBlock()
{
    return false;
}

int BlockEndPortal::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

void BlockEndPortal::onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity)
{
    (void)i;
    (void)j;
    (void)k;
    if (entity == nullptr)
    {
        return;
    }
    EntityPlayer* player = dynamic_cast<EntityPlayer*>(entity);
    if (entity->ridingEntity == nullptr && entity->riddenByEntity == nullptr && player != nullptr && !world->multiplayerWorld)
    {
        player->func_40182_b(1);
    }
}

void BlockEndPortal::randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    double d = (float)i + random.nextFloat();
    double d1 = (float)j + 0.8f;
    double d2 = (float)k + random.nextFloat();
    world->spawnParticle("smoke", d, d1, d2, 0.0, 0.0, 0.0);
}

int BlockEndPortal::getRenderType()
{
    return -1;
}

void BlockEndPortal::onBlockAdded(World* world, int i, int j, int k)
{
    if (bossDefeated)
    {
        return;
    }
    if (world->worldProvider->worldType != 0)
    {
        world->setBlockWithNotify(i, j, k, 0);
        return;
    }
    else
    {
        return;
    }
}

TileEntity* BlockEndPortal::getBlockEntity()
{
    return new TileEntityEndPortal();
}

} // namespace RevisionEngine
