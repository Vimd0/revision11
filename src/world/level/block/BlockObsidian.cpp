#include "world/level/block/BlockObsidian.h"

namespace RevisionEngine
{

BlockObsidian::BlockObsidian(int i, int j) : BlockStone(i, j)
{
}

int BlockObsidian::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 1;
}

int BlockObsidian::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Block::obsidian->blockID;
}

} // namespace RevisionEngine
