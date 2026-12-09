#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Base for leaves and other see-through blocks.
class BlockLeavesBase : public Block
{
    friend class Block;
public:
    bool isOpaqueCube() override;

protected:
    BlockLeavesBase(int i, int j, Material* material, bool flag);

    bool graphicsLevel;
};

} // namespace RevisionEngine
