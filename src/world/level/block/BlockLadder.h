#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Ladder that lets entities climb walls.
class BlockLadder : public Block
{
    friend class Block;
public:
    BlockLadder(int i, int j);

    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual RevisionEngine::util::AxisAlignedBB* getSelectedBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    virtual void onBlockPlaced(World* world, int i, int j, int k, int l) override;
    virtual void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
