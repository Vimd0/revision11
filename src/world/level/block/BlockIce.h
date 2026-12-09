#pragma once

#include "world/level/block/BlockBreakable.h"

namespace RevisionEngine
{

// Ice that melts near light.
class BlockIce : public BlockBreakable
{
    friend class Block;
public:
    BlockIce(int i, int j);

    int getRenderBlockPass() override;
    bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    void harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int getMobilityFlag() override;
    ItemStack* createStackedBlock(int i) override;
};

} // namespace RevisionEngine
