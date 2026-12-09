#include "world/level/levelgen/feature/WorldGenTallGrass.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFlower.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

WorldGenTallGrass::WorldGenTallGrass(int i, int j) : tallGrassID(i), tallGrassMetadata(j)
{
}

bool WorldGenTallGrass::generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k)
{
    for (int l = 0; ((l = world->getBlockId(i, j, k)) == 0 || l == ((Block*)Block::leaves)->blockID) && j > 0; j--)
{
    }
    for (int i1 = 0; i1 < 128; i1++)
    {
        int j1 = (i + random.nextInt(8)) - random.nextInt(8);
        int k1 = (j + random.nextInt(4)) - random.nextInt(4);
        int l1 = (k + random.nextInt(8)) - random.nextInt(8);
        if (world->isAirBlock(j1, k1, l1) && static_cast<BlockFlower*>(Block::blocksList[tallGrassID])->canBlockStay(world, j1, k1, l1))
        {
            world->setBlockAndMetadata(j1, k1, l1, tallGrassID, tallGrassMetadata);
        }
    }

    return true;
}

} // namespace RevisionEngine
