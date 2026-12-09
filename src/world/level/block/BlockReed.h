#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Sugar cane that grows near water.
class BlockReed : public Block
{
    friend class Block;
public:
    BlockReed(int i, int j);

    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    bool canBlockStay(World* world, int i, int j, int k) override;
    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;

protected:
    void checkBlockCoordValid(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
