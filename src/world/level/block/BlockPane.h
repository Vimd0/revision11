#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Thin pane such as glass or iron bars.
class BlockPane : public Block
{
    friend class Block;
public:
    virtual int getSideTextureIndex();
    bool func_35298_d(int i);

    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    void getCollidingBoundingBoxes(World* world, int i, int j, int k, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<RevisionEngine::util::AxisAlignedBB*>& arraylist) override;
    void setBlockBoundsForItemRender() override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;

protected:
    BlockPane(int i, int j, int k, Material* material, bool flag);

private:
    int sideTextureIndex;
    const bool canDropItself;
};

} // namespace RevisionEngine
