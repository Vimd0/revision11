#pragma once

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

// Dispenser that shoots items and arrows.
class BlockDispenser : public BlockContainer
{
    friend class Block;
public:
    int tickRate() override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    TileEntity* getBlockEntity() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    int getBlockTexture(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    int getBlockTextureFromSide(int i) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;

protected:
    BlockDispenser(int i);

private:
    void setDispenserDefaultDirection(World* world, int i, int j, int k);
    void dispenseItem(World* world, int i, int j, int k, RevisionEngine::util::Random& random);
    RevisionEngine::util::Random* dispenserRandom;
};

} // namespace RevisionEngine
