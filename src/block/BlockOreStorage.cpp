#include "block/BlockOreStorage.h"

#include "block/Material.h"

namespace RevisionEngine
{

BlockOreStorage::BlockOreStorage(int i, int j) : Block(i, Material::iron)
{
    blockIndexInTexture = j;
}

int BlockOreStorage::getBlockTextureFromSide(int i)
{
    (void)i;
    return blockIndexInTexture;
}

} // namespace RevisionEngine
