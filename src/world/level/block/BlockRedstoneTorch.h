#pragma once

#include "world/level/block/BlockTorch.h"
#include "world/level/block/RedstoneUpdateInfo.h"

#include <vector>

namespace RevisionEngine
{

class World;
class IBlockAccess;

// Redstone torch that inverts a signal.
class BlockRedstoneTorch : public BlockTorch
{
    friend class Block;
public:
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int tickRate() override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;
    bool isPoweringTo(World* world, int i, int j, int k, int l) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    bool isIndirectlyPoweringTo(World* world, int i, int j, int k, int l) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    bool canProvidePower() override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;

protected:
    BlockRedstoneTorch(int i, int j, bool flag);

private:
    bool checkForBurnout(World* world, int i, int j, int k, bool flag);
    bool func_30002_h(World* world, int i, int j, int k);

    bool torchActive;
    static std::vector<RedstoneUpdateInfo> torchUpdates;
};

} // namespace RevisionEngine
