#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Stone brick with cracked variants.
class BlockStoneBrick : public Block
{
    friend class Block;
public:
    BlockStoneBrick(int i);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int damageDropped(int i) override;
};

} // namespace RevisionEngine
