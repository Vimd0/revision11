#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Pumpkin that can be carved and lit.
class BlockPumpkin : public Block
{
    friend class Block;
public:
    BlockPumpkin(int i, int j, bool flag);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getBlockTextureFromSide(int i) override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving) override;

private:
    bool blockType;
};

} // namespace RevisionEngine
