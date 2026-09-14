#pragma once

#include "item/ItemBlock.h"

namespace RevisionEngine
{

class ItemSapling : public ItemBlock
{
public:
    ItemSapling(int i);

    int getMetadata(int i) override;
    int getIconFromDamage(int i) override;
};

} // namespace RevisionEngine
