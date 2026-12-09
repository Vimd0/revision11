#pragma once

#include "world/level/block/Block.h"
#include "world/level/chunk/ChunkPosition.h"

#include <unordered_set>

namespace RevisionEngine
{

class World;
class IBlockAccess;

// Redstone wire that carries power.
class BlockRedstoneWire : public Block
{
    friend class Block;
public:
    BlockRedstoneWire(int i, int j);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    int colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k) override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    bool isIndirectlyPoweringTo(World* world, int i, int j, int k, int l) override;
    bool isPoweringTo(World* world, int i, int j, int k, int l) override;
    bool canProvidePower() override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    static bool isPowerProviderOrWire(IBlockAccess* iblockaccess, int i, int j, int k, int l);
    static bool func_41053_d(IBlockAccess* iblockaccess, int i, int j, int k, int l);

private:
    void updateAndPropagateCurrentStrength(World* world, int i, int j, int k);
    void calculateCurrentChanges(World* world, int i, int j, int k, int l, int i1, int j1);
    void notifyWireNeighborsOfNeighborChange(World* world, int i, int j, int k);
    int getMaxCurrentStrength(World* world, int i, int j, int k, int l);

    bool wiresProvidePower;
    std::unordered_set<ChunkPosition> blocksNeedingUpdate;
};

} // namespace RevisionEngine
