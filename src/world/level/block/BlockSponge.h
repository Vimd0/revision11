#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Sponge that absorbs nearby water.
class BlockSponge : public Block
{
    friend class Block;
protected:
    BlockSponge(int i);
};

} // namespace RevisionEngine
