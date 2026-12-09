#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class TileEntity;

// Block with an inventory tile entity.
class BlockContainer : public Block
{
    friend class Block;
public:
    virtual TileEntity* getBlockEntity();
    void onBlockAdded(World* world, int i, int j, int k) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;

protected:
    BlockContainer(int i, Material* material);
    BlockContainer(int i, int j, Material* material);
};

} // namespace RevisionEngine
