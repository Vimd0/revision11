#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class EntityPlayer;
class World;

// Stonecutter bench block.
class BlockStonecutter : public Block
{
    friend class Block;
public:
    BlockStonecutter(int i, int j);

    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    int getBlockTextureFromSide(int i) override;
};

} // namespace RevisionEngine
