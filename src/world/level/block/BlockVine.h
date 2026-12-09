#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Vine that spreads across walls.
class BlockVine : public Block
{
    friend class Block;
public:
    BlockVine(int i);

    void setBlockBoundsForItemRender() override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    int getRenderType() override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    bool canPlaceBlockOnSide(World* world, int i, int j, int k, int l) override;
    int getBlockColor() override;
    int getRenderColor(int i) override;
    int colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void onBlockPlaced(World* world, int i, int j, int k, int l) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    void harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l) override;

private:
    bool canBePlacedOn(int i);
    bool canVineStay(World* world, int i, int j, int k);
};

} // namespace RevisionEngine