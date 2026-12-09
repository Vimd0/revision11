#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Locked chest that cannot be opened.
class BlockLockedChest : public Block
{
    friend class Block;
public:
    int getBlockTextureFromSide(int i) override;

protected:
    BlockLockedChest(int i);
};

} // namespace RevisionEngine
