#include "world/level/levelgen/feature/WorldGenMinable.h"

#include "world/level/block/Block.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

WorldGenMinable::WorldGenMinable(int i, int j) : minableBlockId(i), numberOfBlocks(j)
{
}

bool WorldGenMinable::generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k)
{
    float f = random.nextFloat() * 3.141593f;
    double d = (float)(i + 8) + (RevisionEngine::util::MathHelper::sin(f) * (float)numberOfBlocks) / 8.0f;
    double d1 = (float)(i + 8) - (RevisionEngine::util::MathHelper::sin(f) * (float)numberOfBlocks) / 8.0f;
    double d2 = (float)(k + 8) + (RevisionEngine::util::MathHelper::cos(f) * (float)numberOfBlocks) / 8.0f;
    double d3 = (float)(k + 8) - (RevisionEngine::util::MathHelper::cos(f) * (float)numberOfBlocks) / 8.0f;
    double d4 = (j + random.nextInt(3)) - 2;
    double d5 = (j + random.nextInt(3)) - 2;
    for (int l = 0; l <= numberOfBlocks; l++)
    {
        double d6 = d + ((d1 - d) * (double)l) / (double)numberOfBlocks;
        double d7 = d4 + ((d5 - d4) * (double)l) / (double)numberOfBlocks;
        double d8 = d2 + ((d3 - d2) * (double)l) / (double)numberOfBlocks;
        double d9 = (random.nextDouble() * (double)numberOfBlocks) / 16.0;
        double d10 = (double)(RevisionEngine::util::MathHelper::sin(((float)l * 3.141593f) / (float)numberOfBlocks) + 1.0f) * d9 + 1.0;
        double d11 = (double)(RevisionEngine::util::MathHelper::sin(((float)l * 3.141593f) / (float)numberOfBlocks) + 1.0f) * d9 + 1.0;
        int i1 = RevisionEngine::util::MathHelper::floor_double(d6 - d10 / 2.0);
        int j1 = RevisionEngine::util::MathHelper::floor_double(d7 - d11 / 2.0);
        int k1 = RevisionEngine::util::MathHelper::floor_double(d8 - d10 / 2.0);
        int l1 = RevisionEngine::util::MathHelper::floor_double(d6 + d10 / 2.0);
        int i2 = RevisionEngine::util::MathHelper::floor_double(d7 + d11 / 2.0);
        int j2 = RevisionEngine::util::MathHelper::floor_double(d8 + d10 / 2.0);
        for (int k2 = i1; k2 <= l1; k2++)
        {
            double d12 = (((double)k2 + 0.5) - d6) / (d10 / 2.0);
            if (d12 * d12 >= 1.0)
            {
                continue;
            }
            for (int l2 = j1; l2 <= i2; l2++)
            {
                double d13 = (((double)l2 + 0.5) - d7) / (d11 / 2.0);
                if (d12 * d12 + d13 * d13 >= 1.0)
                {
                    continue;
                }
                for (int i3 = k1; i3 <= j2; i3++)
                {
                    double d14 = (((double)i3 + 0.5) - d8) / (d10 / 2.0);
                    if (d12 * d12 + d13 * d13 + d14 * d14 < 1.0 && world->getBlockId(k2, l2, i3) == Block::stone->blockID)
                    {
                        world->setBlock(k2, l2, i3, minableBlockId);
                    }
                }
            }
        }
    }

    return true;
}

} // namespace RevisionEngine
