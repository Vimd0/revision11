#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Storage block for a metal or gem.
class BlockOreStorage : public Block
{
    friend class Block;
public:
    BlockOreStorage(int i, int j);

    int getBlockTextureFromSide(int i) override;
};

} // namespace RevisionEngine
