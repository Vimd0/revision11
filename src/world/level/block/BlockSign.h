#pragma once

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine
{

class TileEntity;

// Sign that shows text.
class BlockSign : public BlockContainer
{
    friend class Block;
public:
    BlockSign(int i, const void* class1, bool flag);

    int getRenderType() override;
    bool renderAsNormalBlock() override;
    bool isOpaqueCube() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    TileEntity* getBlockEntity() override;
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual RevisionEngine::util::AxisAlignedBB* getSelectedBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    virtual void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;

private:
    const void* signEntityClass;
    bool isFreestanding;
};

} // namespace RevisionEngine
