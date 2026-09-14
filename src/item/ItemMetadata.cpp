#include "item/ItemMetadata.h"

#include "block/Block.h"

namespace RevisionEngine
{

ItemMetadata::ItemMetadata(int i, Block* block) : ItemBlock(i)
{
    field_35437_a = block;
    setMaxDamage(0);
    setHasSubtypes(true);
}

int ItemMetadata::getIconFromDamage(int i)
{
    return field_35437_a->getBlockTextureFromSideAndMetadata(2, i);
}

int ItemMetadata::getMetadata(int i)
{
    return i;
}

} // namespace RevisionEngine
