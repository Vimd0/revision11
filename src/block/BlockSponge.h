#pragma once

#include "block/Block.h"

namespace RevisionEngine
{

class BlockSponge : public Block
{
    friend class Block;
protected:
    BlockSponge(int i);
};

} // namespace RevisionEngine
