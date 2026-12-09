#include "world/level/levelgen/WorldGenerator.h"
#include "world/level/World.h"

namespace RevisionEngine
{

WorldGenerator::WorldGenerator() : field_41061_a(false)
{
}

WorldGenerator::WorldGenerator(bool flag) : field_41061_a(flag)
{
}

void WorldGenerator::func_517_a(double d, double d1, double d2)
{
    (void)d;
    (void)d1;
    (void)d2;
}

void WorldGenerator::func_41060_a(World* world, int i, int j, int k, int l, int i1)
{
    if (field_41061_a)
    {
        world->setBlockAndMetadataWithNotify(i, j, k, l, i1);
    }
    else
    {
        world->setBlockAndMetadata(i, j, k, l, i1);
    }
}

} // namespace RevisionEngine
