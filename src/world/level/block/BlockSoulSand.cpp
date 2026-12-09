#include "world/level/block/BlockSoulSand.h"

#include "world/entity/Entity.h"
#include "world/level/material/Material.h"
#include "world/phys/AxisAlignedBB.h"

namespace RevisionEngine
{

BlockSoulSand::BlockSoulSand(int i, int j) : Block(i, j, Material::sand)
{
}

RevisionEngine::util::AxisAlignedBB* BlockSoulSand::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    (void)world;
    float f = 0.125f;
    return RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(i, j, k, i + 1, (float)(j + 1) - f, k + 1);
}

void BlockSoulSand::onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    entity->motionX *= 0.40000000000000002;
    entity->motionZ *= 0.40000000000000002;
}

} // namespace RevisionEngine
