#include "world/level/block/NetherReactorPattern.h"

#include "world/level/block/Block.h"

namespace RevisionEngine
{

NetherReactorPattern::NetherReactorPattern() : pattern{}
{
    const int gold = Block::blockGold != nullptr ? Block::blockGold->blockID : 0;
    const int cobblestone = Block::cobblestone != nullptr ? Block::cobblestone->blockID : 0;
    const int reactor = Block::netherReactor != nullptr ? Block::netherReactor->blockID : 0;

    // Bottom layer
    pattern[0][0][0] = gold;
    pattern[0][0][1] = cobblestone;
    pattern[0][0][2] = gold;
    pattern[0][1][0] = cobblestone;
    pattern[0][1][1] = cobblestone;
    pattern[0][1][2] = cobblestone;
    pattern[0][2][0] = gold;
    pattern[0][2][1] = cobblestone;
    pattern[0][2][2] = gold;

    // Middle layer
    pattern[1][0][0] = cobblestone;
    pattern[1][0][2] = cobblestone;
    pattern[1][1][1] = reactor;
    pattern[1][2][0] = cobblestone;
    pattern[1][2][2] = cobblestone;

    // Top layer
    pattern[2][0][1] = cobblestone;
    pattern[2][1][0] = cobblestone;
    pattern[2][1][1] = cobblestone;
    pattern[2][1][2] = cobblestone;
    pattern[2][2][1] = cobblestone;
}

int NetherReactorPattern::getBlockId(int level, int x, int z) const
{
    return pattern[level][x][z];
}

} // namespace RevisionEngine
