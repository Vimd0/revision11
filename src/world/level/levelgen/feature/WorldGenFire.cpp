#include "world/level/levelgen/feature/WorldGenFire.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

WorldGenFire::WorldGenFire() : WorldGenerator()
{
}

bool WorldGenFire::generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k)
{
    for (int l = 0; l < 64; l++)
    {
        int nf1a = random.nextInt(8);
        int nf1b = random.nextInt(8);
        int i1 = (i + nf1a) - nf1b;
        int nf2a = random.nextInt(4);
        int nf2b = random.nextInt(4);
        int j1 = (j + nf2a) - nf2b;
        int nf3a = random.nextInt(8);
        int nf3b = random.nextInt(8);
        int k1 = (k + nf3a) - nf3b;
        if (world->isAirBlock(i1, j1, k1) && world->getBlockId(i1, j1 - 1, k1) == Block::netherrack->blockID)
        {
            world->setBlockWithNotify(i1, j1, k1, Block::fire->blockID);
        }
    }
    return true;
}

} // namespace RevisionEngine
