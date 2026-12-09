#include "world/level/block/BlockGlowingObsidian.h"

#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockGlowingObsidian::BlockGlowingObsidian(int i, int j) : BlockObsidian(i, j)
{
}

void BlockGlowingObsidian::randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random&)
{
    const float offset = 1.0f / 16.0f;
    for (int side = 0; side < 6; side++)
    {
        float x = static_cast<float>(i) + world->rand->nextFloat();
        float y = static_cast<float>(j) + world->rand->nextFloat();
        float z = static_cast<float>(k) + world->rand->nextFloat();

        if (side == 0 && !world->isBlockNormalCube(i, j + 1, k))
        {
            y = static_cast<float>(j) + 1.0f + offset;
        }
        if (side == 1 && !world->isBlockNormalCube(i, j - 1, k))
        {
            y = static_cast<float>(j) - offset;
        }
        if (side == 2 && !world->isBlockNormalCube(i, j, k + 1))
        {
            z = static_cast<float>(k) + 1.0f + offset;
        }
        if (side == 3 && !world->isBlockNormalCube(i, j, k - 1))
        {
            z = static_cast<float>(k) - offset;
        }
        if (side == 4 && !world->isBlockNormalCube(i + 1, j, k))
        {
            x = static_cast<float>(i) + 1.0f + offset;
        }
        if (side == 5 && !world->isBlockNormalCube(i - 1, j, k))
        {
            x = static_cast<float>(i) - offset;
        }

        if (x < static_cast<float>(i) || x > static_cast<float>(i + 1) || y < 0.0f || y > static_cast<float>(j + 1) || z < static_cast<float>(k) || z > static_cast<float>(k + 1))
        {
            world->spawnParticle("reddust", x, y, z, 0.0, 0.0, 0.0);
        }
    }
}

} // namespace RevisionEngine
