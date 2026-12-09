#include "world/level/levelgen/feature/WorldGenPumpkin.h"

#include "world/level/block/Block.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

WorldGenPumpkin::WorldGenPumpkin()
{
}

bool WorldGenPumpkin::generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k)
{
    for (int l = 0; l < 64; l++)
    {
        int i1 = (i + random.nextInt(8)) - random.nextInt(8);
        int j1 = (j + random.nextInt(4)) - random.nextInt(4);
        int k1 = (k + random.nextInt(8)) - random.nextInt(8);
        if (world->isAirBlock(i1, j1, k1) && world->getBlockId(i1, j1 - 1, k1) == ((Block*)Block::grass)->blockID && Block::pumpkin->canPlaceBlockAt(world, i1, j1, k1))
        {
            world->setBlockAndMetadata(i1, j1, k1, Block::pumpkin->blockID, random.nextInt(4));
        }
    }

    return true;
}

} // namespace RevisionEngine
