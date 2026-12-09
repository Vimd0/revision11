#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Cake that restores hunger one slice at a time.
class BlockCake : public Block
{
    friend class Block;
public:
    BlockCake(int i, int j);

    void setBlockBoundsForItemRender() override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getBlockTextureFromSide(int i) override;
    bool renderAsNormalBlock() override;
    bool isOpaqueCube() override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    virtual void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual RevisionEngine::util::AxisAlignedBB* getSelectedBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    virtual void onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    virtual bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    virtual void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    virtual bool canBlockStay(World* world, int i, int j, int k) override;

private:
    void eatCakeSlice(World* world, int i, int j, int k, EntityPlayer* entityplayer);
};

} // namespace RevisionEngine
