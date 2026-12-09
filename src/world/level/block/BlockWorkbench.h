#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class EntityPlayer;
class World;

// Crafting table that opens the crafting screen.
class BlockWorkbench : public Block
{
    friend class Block;
public:
    BlockWorkbench(int i);

    int getBlockTextureFromSide(int i) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine
