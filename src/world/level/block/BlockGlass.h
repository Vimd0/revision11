#pragma once

#include "world/level/block/BlockBreakable.h"

namespace RevisionEngine
{

// Glass that drops nothing when broken.
class BlockGlass : public BlockBreakable
{
    friend class Block;
public:
    BlockGlass(int i, int j, Material* material, bool flag);

    int quantityDropped(RevisionEngine::util::Random& random) override;
    int getRenderBlockPass() override;
};

} // namespace RevisionEngine
