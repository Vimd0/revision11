#include "world/level/block/BlockWeb.h"

#include "world/entity/Entity.h"
#include "world/item/Item.h"
#include "world/level/material/Material.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockWeb::BlockWeb(int i, int j) : Block(i, j, Material::web)
{
}

void BlockWeb::onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    entity->setInWeb();
}

bool BlockWeb::isOpaqueCube()
{
    return false;
}

RevisionEngine::util::AxisAlignedBB* BlockWeb::getCollisionBoundingBoxFromPool(World* world, int i, int j, int k)
{
    (void)world;
    (void)i;
    (void)j;
    (void)k;
    return nullptr;
}

int BlockWeb::getRenderType()
{
    return 1;
}

bool BlockWeb::renderAsNormalBlock()
{
    return false;
}

int BlockWeb::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::silk->shiftedIndex;
}

} // namespace RevisionEngine
