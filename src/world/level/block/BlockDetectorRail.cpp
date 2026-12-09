#include "world/level/block/BlockDetectorRail.h"

#include "world/entity/item/EntityMinecart.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"

namespace RevisionEngine
{

BlockDetectorRail::BlockDetectorRail(int i, int j) : BlockRail(i, j, true)
{
    setTickOnLoad(true);
}

int BlockDetectorRail::tickRate()
{
    return 20;
}

bool BlockDetectorRail::canProvidePower()
{
    return true;
}

void BlockDetectorRail::onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity)
{
    (void)entity;
    if (world->multiplayerWorld)
    {
        return;
    }
    int l = world->getBlockMetadata(i, j, k);
    if ((l & 8) != 0)
    {
        return;
    }
    else
    {
        setStateIfMinecartInteractsWithRail(world, i, j, k, l);
        return;
    }
}

void BlockDetectorRail::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    (void)random;
    if (world->multiplayerWorld)
    {
        return;
    }
    int l = world->getBlockMetadata(i, j, k);
    if ((l & 8) == 0)
    {
        return;
    }
    else
    {
        setStateIfMinecartInteractsWithRail(world, i, j, k, l);
        return;
    }
}

bool BlockDetectorRail::isPoweringTo(World* world, int i, int j, int k, int l)
{
    (void)l;
    return (world->getBlockMetadata(i, j, k) & 8) != 0;
}

bool BlockDetectorRail::isIndirectlyPoweringTo(World* world, int i, int j, int k, int l)
{
    if ((world->getBlockMetadata(i, j, k) & 8) == 0)
    {
        return false;
    }
    else
    {
        return l == 1;
    }
}

void BlockDetectorRail::setStateIfMinecartInteractsWithRail(World* world, int i, int j, int k, int l)
{
    bool flag = (l & 8) != 0;
    bool flag1 = false;
    float f = 0.125f;
    RevisionEngine::util::AxisAlignedBB* aabb = RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool((double)i + f, j, (double)k + f, (double)(i + 1) - f, (double)(j + 1) - f, (double)(k + 1) - f);
    std::vector<Entity*>& list = world->getEntitiesWithinAABB<RevisionEngine::EntityMinecart>(aabb);
    if (list.size() > 0)
    {
        flag1 = true;
    }
    if (flag1 && !flag)
    {
        world->setBlockMetadataWithNotify(i, j, k, l | 8);
        world->notifyBlocksOfNeighborChange(i, j, k, blockID);
        world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
        world->markBlocksDirty(i, j, k, i, j, k);
    }
    if (!flag1 && flag)
    {
        world->setBlockMetadataWithNotify(i, j, k, l & 7);
        world->notifyBlocksOfNeighborChange(i, j, k, blockID);
        world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
        world->markBlocksDirty(i, j, k, i, j, k);
    }
    if (flag1)
    {
        world->scheduleBlockUpdate(i, j, k, blockID, tickRate());
    }
}

} // namespace RevisionEngine
