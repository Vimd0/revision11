#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class World;
class IBlockAccess;
class EntityLiving;

// Repeater that delays and shapes redstone.
class BlockRedstoneRepeater : public Block
{
    friend class Block;
public:
    static const double repeaterTorchOffset[4];

    bool renderAsNormalBlock() override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    bool canBlockStay(World* world, int i, int j, int k) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    int getRenderType() override;
    int getBlockTextureFromSide(int i) override;
    bool isIndirectlyPoweringTo(World* world, int i, int j, int k, int l) override;
    bool isPoweringTo(World* world, int i, int j, int k, int l) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    bool canProvidePower() override;
    void onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving) override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    void onBlockDestroyedByPlayer(World* world, int i, int j, int k, int l) override;
    bool isOpaqueCube() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;

protected:
    BlockRedstoneRepeater(int i, bool flag);

public:
    int getInputSignal(IBlockAccess* iblockaccess, int i, int j, int k, int l) const;

private:
    bool ignoreTick(World* world, int i, int j, int k, int l);

    static const int repeaterState[4];
    const bool isRepeaterPowered;
};

} // namespace RevisionEngine
