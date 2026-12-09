#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class BlockDirt : public Block
{
    friend class Block;
protected:
    BlockDirt(int i, int j);
};

} // namespace RevisionEngine
