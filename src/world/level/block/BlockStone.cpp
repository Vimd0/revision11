#include "world/level/block/BlockStone.h"

#include "world/level/material/Material.h"

namespace RevisionEngine
{

BlockStone::BlockStone(int i, int j) : Block(i, j, Material::rock)
{
}

int BlockStone::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Block::cobblestone->blockID;
}

} // namespace RevisionEngine
