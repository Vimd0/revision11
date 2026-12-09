#include "world/level/levelgen/feature/WorldGenForest.h"

#include <cstdlib>

#include "world/level/block/Block.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

WorldGenForest::WorldGenForest(bool flag) : WorldGenerator(flag)
{
}

bool WorldGenForest::generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k)
{
    int l = random.nextInt(3) + 5;
    bool flag = true;
    if (j < 1 || j + l + 1 > world->worldHeight)
    {
        return false;
    }
    for (int i1 = j; i1 <= j + 1 + l; i1++)
    {
        int byte0 = 1;
        if (i1 == j)
        {
            byte0 = 0;
        }
        if (i1 >= (j + 1 + l) - 2)
        {
            byte0 = 2;
        }
        for (int i2 = i - byte0; i2 <= i + byte0 && flag; i2++)
        {
            for (int l2 = k - byte0; l2 <= k + byte0 && flag; l2++)
            {
                if (i1 >= 0 && i1 < world->worldHeight)
                {
                    int j3 = world->getBlockId(i2, i1, l2);
                    if (j3 != 0 && j3 != ((Block*)Block::leaves)->blockID)
                    {
                        flag = false;
                    }
                }
                else
                {
                    flag = false;
                }
            }
        }
    }

    if (!flag)
    {
        return false;
    }
    int j1 = world->getBlockId(i, j - 1, k);
    if (j1 != ((Block*)Block::grass)->blockID && j1 != Block::dirt->blockID || j >= world->worldHeight - l - 1)
    {
        return false;
    }
    world->setBlock(i, j - 1, k, Block::dirt->blockID);
    for (int k1 = (j - 3) + l; k1 <= j + l; k1++)
    {
        int j2 = k1 - (j + l);
        int i3 = 1 - j2 / 2;
        for (int k3 = i - i3; k3 <= i + i3; k3++)
        {
            int l3 = k3 - i;
            for (int i4 = k - i3; i4 <= k + i3; i4++)
            {
                int j4 = i4 - k;
                if ((std::abs(l3) != i3 || std::abs(j4) != i3 || random.nextInt(2) != 0 && j2 != 0) && !Block::opaqueCubeLookup[static_cast<std::size_t>(world->getBlockId(k3, k1, i4))])
                {
                    func_41060_a(world, k3, k1, i4, ((Block*)Block::leaves)->blockID, 2);
                }
            }
        }
    }

    for (int l1 = 0; l1 < l; l1++)
    {
        int k2 = world->getBlockId(i, j + l1, k);
        if (k2 == 0 || k2 == ((Block*)Block::leaves)->blockID)
        {
            func_41060_a(world, i, j + l1, k, Block::wood->blockID, 2);
        }
    }

    return true;
}

} // namespace RevisionEngine
