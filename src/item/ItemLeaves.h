#pragma once

#include "item/ItemBlock.h"

namespace RevisionEngine
{

class ItemLeaves : public ItemBlock
{
public:
    ItemLeaves(int i);

    int getMetadata(int i) override;
    int getIconFromDamage(int i) override;
    int getColorFromDamage(int i, int j) override;
};

} // namespace RevisionEngine
