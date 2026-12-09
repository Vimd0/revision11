#include "world/level/block/BlockLog.h"

#include "world/level/block/BlockLeaves.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"

namespace RevisionEngine
{

BlockLog::BlockLog(int i) : Block(i, Material::wood)
{
    blockIndexInTexture = 20;
}

int BlockLog::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 1;
}

int BlockLog::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Block::wood->blockID;
}

int BlockLog::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (i == 1)
    {
        return 21;
    }
    if (i == 0)
    {
        return 21;
    }
    if (j == 1)
    {
        return 116;
    }
    return j != 2 ? 20 : 117;
}

int BlockLog::damageDropped(int i)
{
    return i;
}

void BlockLog::onBlockRemoval(World* world, int i, int j, int k)
{
    int byte0 = 4;
    int l = byte0 + 1;
    if (world->checkChunksExist(i - l, j - l, k - l, i + l, j + l, k + l))
    {
        for (int i1 = -byte0; i1 <= byte0; i1++)
        {
            for (int j1 = -byte0; j1 <= byte0; j1++)
            {
                for (int k1 = -byte0; k1 <= byte0; k1++)
                {
                    int l1 = world->getBlockId(i + i1, j + j1, k + k1);
                    if (l1 != Block::leaves->blockID)
                    {
                        continue;
                    }
                    int i2 = world->getBlockMetadata(i + i1, j + j1, k + k1);
                    if ((i2 & 8) == 0)
                    {
                        world->setBlockMetadata(i + i1, j + j1, k + k1, i2 | 8);
                    }
                }
            }
        }
    }
}

} // namespace RevisionEngine
