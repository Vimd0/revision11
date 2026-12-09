#pragma once

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine
{

// Note block that plays a tuned note.
class BlockNote : public BlockContainer
{
    friend class Block;
public:
    BlockNote(int i);

    int getBlockTextureFromSide(int i) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    void onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    TileEntity* getBlockEntity() override;
    void powerBlock(World* world, int i, int j, int k, int l, int i1) override;
};

} // namespace RevisionEngine
