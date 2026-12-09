#pragma once

#include <vector>

#include "world/level/block/Block.h"

namespace RevisionEngine::util
{
class AxisAlignedBB;
}

namespace RevisionEngine
{

class EntityLiving;

// End portal frame that holds an eye of ender.
class BlockEndPortalFrame : public Block
{
    friend class Block;
public:
    BlockEndPortalFrame(int i);

    static bool isEnderEyeInserted(int i);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    bool isOpaqueCube() override;
    int getRenderType() override;
    void setBlockBoundsForItemRender() override;
    void getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    void onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving) override;
};

} // namespace RevisionEngine
