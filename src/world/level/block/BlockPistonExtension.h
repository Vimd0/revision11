#pragma once

#include "world/level/block/Block.h"

#include <vector>

namespace RevisionEngine::util
{
class AxisAlignedBB;
class Random;
}

namespace RevisionEngine
{

class World;

// Piston arm block during and after a push.
class BlockPistonExtension : public Block
{
    friend class Block;
public:
    BlockPistonExtension(int i, int j);

    void func_31052_a_(int i);
    void func_31051_a();
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getRenderType() override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    bool canPlaceBlockOnSide(World* world, int i, int j, int k, int l) override;
    void getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist) override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;

    static int func_31050_c(int i);

private:
    int field_31053_a;
};

} // namespace RevisionEngine