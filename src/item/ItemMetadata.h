#pragma once

#include "item/ItemBlock.h"

#include <vector>

namespace RevisionEngine
{

class ItemMetadata : public ItemBlock
{
public:
    ItemMetadata(int i, Block* block);

    int getIconFromDamage(int i) override;
    int getMetadata(int i) override;

private:
    Block* field_35437_a;
};

} // namespace RevisionEngine
