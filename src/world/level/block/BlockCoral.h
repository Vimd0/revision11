#pragma once

#include "world/level/block/BlockLeavesBase.h"

namespace RevisionEngine
{

// Coral block with a bigger hitbox than normal blocks.
class BlockCoral : public BlockLeavesBase
{
    friend class Block;
public:
    int getRenderColor(int i) override;
    int colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k) override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    bool isOpaqueCube() override;
    void setGraphicsLevel(bool flag);

protected:
    BlockCoral(int i, int j);

private:
    int baseIndexInPNG;
};

} // namespace RevisionEngine
