#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Dirt that can grow grass and mycelium.
class BlockDirt : public Block
{
    friend class Block;
protected:
    BlockDirt(int i, int j);
};

} // namespace RevisionEngine
