#include "world/level/block/BlockStonecutter.h"

#include "world/entity/player/EntityPlayer.h"
#include "world/level/World.h"

namespace RevisionEngine
{

BlockStonecutter::BlockStonecutter(int i, int j) : Block(i, j, Material::rock)
{
}

bool BlockStonecutter::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (entityplayer != nullptr)
    {
        entityplayer->displayStonecutterGUI(i, j, k);
    }
    (void)world;
    return true;
}

int BlockStonecutter::getBlockTextureFromSide(int i)
{
    if (i == 1)
    {
        return 9 + 10 * 16;
    }
    if (i == 0)
    {
        return 14 + 3 * 16;
    }
    if (i == 2 || i == 3)
    {
        return 8 + 10 * 16;
    }
    return 13 + 2 * 16;
}

} // namespace RevisionEngine
