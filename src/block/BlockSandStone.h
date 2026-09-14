#pragma once

#include "block/Block.h"

namespace RevisionEngine
{

class BlockSandStone : public Block
{
    friend class Block;
public:
    BlockSandStone(int i);

    int getBlockTextureFromSide(int i) override;
};

} // namespace RevisionEngine
