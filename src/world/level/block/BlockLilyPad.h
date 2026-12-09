#pragma once

#include "world/level/block/BlockFlower.h"

namespace RevisionEngine
{

// Lily pad that entities can stand on.
class BlockLilyPad : public BlockFlower
{
    friend class Block;
public:
    int getRenderType() override;
    int getBlockColor() override;
    int getRenderColor(int i) override;
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual int colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k) override;
    virtual bool canBlockStay(World* world, int i, int j, int k) override;

protected:
    BlockLilyPad(int i, int j);
    bool canThisPlantGrowOnThisBlockID(int i) override;
};

} // namespace RevisionEngine
