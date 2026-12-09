#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Block that renders its neighbors through it.
class BlockBreakable : public Block
{
    friend class Block;
public:
    bool isOpaqueCube() override;
    bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;

protected:
    BlockBreakable(int i, int j, Material* material, bool flag);

private:
    bool localFlag;
};

} // namespace RevisionEngine
