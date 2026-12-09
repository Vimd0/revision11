#include "world/level/block/BlockCarriedGrass.h"

namespace RevisionEngine
{

BlockCarriedGrass::BlockCarriedGrass(int i, int j) : Block(i, j, Material::grass)
{
}

int BlockCarriedGrass::getBlockTextureFromSideAndMetadata(int i, int)
{
    if (i == 1)
    {
        return 12 * 16 + 12;
    }
    return 3;
}

int BlockCarriedGrass::quantityDropped(RevisionEngine::util::Random&)
{
    return 0;
}

int BlockCarriedGrass::idDropped(int, RevisionEngine::util::Random&, int)
{
    return 0;
}

} // namespace RevisionEngine
