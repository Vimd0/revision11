#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Flower or mushroom with color and drop variants.
class BlockFlower : public Block
{
    friend class Block;
public:
    BlockFlower(int i, int j);

    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    bool canBlockStay(World* world, int i, int j, int k) override;
    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;

protected:
    virtual bool canThisPlantGrowOnThisBlockID(int i);
    void checkFlowerChange(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
