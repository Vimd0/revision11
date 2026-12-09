#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

// TNT that explodes when lit.
class BlockTNT : public Block
{
    friend class Block;
public:
    BlockTNT(int i, int j);

    int getBlockTextureFromSide(int i) override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    void onBlockDestroyedByExplosion(World* world, int i, int j, int k) override;
    void onBlockDestroyedByPlayer(World* world, int i, int j, int k, int l) override;
    void onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;

protected:
    ItemStack* createStackedBlock(int i) override;
};

} // namespace RevisionEngine
