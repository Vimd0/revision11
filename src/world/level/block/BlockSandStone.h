#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Sandstone with face variants.
class BlockSandStone : public Block
{
    friend class Block;
public:
    BlockSandStone(int i);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getBlockTextureFromSide(int i) override;
    int damageDropped(int i) override;
};

} // namespace RevisionEngine
