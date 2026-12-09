#pragma once

#include "world/item/ItemBlock.h"

namespace RevisionEngine
{

// Places a piston that faces the player.
class ItemPiston : public ItemBlock
{
public:
    ItemPiston(int i);

    int getMetadata(int i) override;
};

} // namespace RevisionEngine
