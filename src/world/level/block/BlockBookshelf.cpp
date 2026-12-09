#include "world/level/block/BlockBookshelf.h"

#include "world/item/Item.h"
#include "world/level/material/Material.h"

namespace RevisionEngine
{

BlockBookshelf::BlockBookshelf(int i, int j) : Block(i, j, Material::wood)
{
}

int BlockBookshelf::getBlockTextureFromSide(int i)
{
    if (i <= 1)
    {
        return 4;
    }
    else
    {
        return blockIndexInTexture;
    }
}

int BlockBookshelf::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 3;
}

int BlockBookshelf::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::book->shiftedIndex;
}

} // namespace RevisionEngine
