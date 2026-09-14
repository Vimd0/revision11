#pragma once

#include "item/ItemBlock.h"

namespace RevisionEngine
{

class ItemPiston : public ItemBlock
{
public:
    ItemPiston(int i);

    int getMetadata(int i) override;
};

} // namespace RevisionEngine
