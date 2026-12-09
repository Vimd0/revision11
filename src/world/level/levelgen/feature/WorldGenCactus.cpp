#include "world/level/levelgen/feature/WorldGenCactus.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockCactus.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

WorldGenCactus::WorldGenCactus()
{
}

bool WorldGenCactus::generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k)
{
    for (int l = 0; l < 10; l++)
    {
        int i1 = (i + random.nextInt(8)) - random.nextInt(8);
        int j1 = (j + random.nextInt(4)) - random.nextInt(4);
        int k1 = (k + random.nextInt(8)) - random.nextInt(8);
        if (!world->isAirBlock(i1, j1, k1))
        {
            continue;
        }
        int l1 = 1 + random.nextInt(random.nextInt(3) + 1);
        for (int i2 = 0; i2 < l1; i2++)
        {
            if (Block::cactus->canBlockStay(world, i1, j1 + i2, k1))
            {
                world->setBlock(i1, j1 + i2, k1, Block::cactus->blockID);
            }
        }
    }

    return true;
}

} // namespace RevisionEngine
