#include "world/level/block/BlockButtonWood.h"

#include "world/level/block/Block.h"

namespace RevisionEngine
{

BlockButtonWood::BlockButtonWood(int i) : BlockButton(i, Block::planks->blockIndexInTexture, true)
{
}

int BlockButtonWood::getBlockTextureFromSide(int)
{
    return Block::planks->getBlockTextureFromSide(1);
}

int BlockButtonWood::tickRate()
{
    return 20;
}

const char* BlockButtonWood::getClickSound() const
{
    return "random.wood click";
}

} // namespace RevisionEngine
