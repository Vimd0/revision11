#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class BlockNetherrack : public Block
{
    friend class Block;
public:
    BlockNetherrack(int i, int j);
};

} // namespace RevisionEngine
