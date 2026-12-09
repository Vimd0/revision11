#include "world/level/block/BlockDeadBush.h"

#include "util/Random.h"

namespace RevisionEngine
{

BlockDeadBush::BlockDeadBush(int i, int j) : BlockFlower(i, j)
{
    float f = 0.4f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, 0.8f, 0.5f + f);
}

bool BlockDeadBush::canThisPlantGrowOnThisBlockID(int i)
{
    return i == Block::sand->blockID;
}

int BlockDeadBush::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)i;
    (void)j;
    return blockIndexInTexture;
}

int BlockDeadBush::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return -1;
}

} // namespace RevisionEngine
