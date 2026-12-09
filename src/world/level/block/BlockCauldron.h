#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Cauldron that holds water.
class BlockCauldron : public Block
{
    friend class Block;
public:
    BlockCauldron(int i);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    void getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist) override;
    void setBlockBoundsForItemRender() override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    bool isOpaqueCube() override;
    int getRenderType() override;
    bool renderAsNormalBlock() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
};

} // namespace RevisionEngine
