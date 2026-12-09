#include "world/item/ItemPiston.h"

namespace RevisionEngine
{

ItemPiston::ItemPiston(int i) : ItemBlock(i)
{
}

int ItemPiston::getMetadata(int i)
{
    (void)i;
    return 7;
}

} // namespace RevisionEngine
