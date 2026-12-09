#include "world/level/levelgen/feature/WorldGenFlowers.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFlower.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

WorldGenFlowers::WorldGenFlowers(int i) : plantBlockId(i)
{
}

bool WorldGenFlowers::generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k)
{
    for (int l = 0; l < 64; l++)
    {
        int i1 = (i + random.nextInt(8)) - random.nextInt(8);
        int j1 = (j + random.nextInt(4)) - random.nextInt(4);
        int k1 = (k + random.nextInt(8)) - random.nextInt(8);
        if (world->isAirBlock(i1, j1, k1) && static_cast<BlockFlower*>(Block::blocksList[plantBlockId])->canBlockStay(world, i1, j1, k1))
        {
            world->setBlock(i1, j1, k1, plantBlockId);
        }
    }

    return true;
}

} // namespace RevisionEngine
