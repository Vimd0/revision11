#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

// Fire that spreads and burns entities.
class BlockFire : public Block
{
    friend class Block;
public:
    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int tickRate() override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    bool isCollidable() override;
    bool canBlockCatchFire(IBlockAccess* iblockaccess, int i, int j, int k);
    int getChanceToEncourageFire(World* world, int i, int j, int k, int l);
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;

protected:
    BlockFire(int i, int j);

    void initializeBlock() override;

private:
    void setBurnRate(int i, int j, int k);
    void tryToCatchBlockOnFire(World* world, int i, int j, int k, int l, RevisionEngine::util::Random& random, int i1);
    bool func_263_h(World* world, int i, int j, int k);
    int getChanceOfNeighborsEncouragingFire(World* world, int i, int j, int k);

    int chanceToEncourageFire[256];
    int abilityToCatchFire[256];
};

} // namespace RevisionEngine