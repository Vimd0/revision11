#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class BlockOreStorage : public Block
{
    friend class Block;
public:
    BlockOreStorage(int i, int j);

    int getBlockTextureFromSide(int i) override;
};

} // namespace RevisionEngine
