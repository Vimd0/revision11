#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Snow layer that grows and melts.
class BlockSnow : public Block
{
    friend class Block;
public:
    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    void harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l) override;

protected:
    BlockSnow(int i, int j);

private:
    bool func_314_h(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
