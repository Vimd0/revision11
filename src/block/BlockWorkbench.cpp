#include "block/BlockWorkbench.h"

#include "entity/EntityPlayer.h"
#include "block/Material.h"
#include "world/World.h"

namespace RevisionEngine
{

BlockWorkbench::BlockWorkbench(int i) : Block(i, Material::wood)
{
    blockIndexInTexture = 59;
}

int BlockWorkbench::getBlockTextureFromSide(int i)
{
    if (i == 1)
    {
        return blockIndexInTexture - 16;
    }
    if (i == 0)
    {
        return Block::planks->getBlockTextureFromSide(0);
    }
    if (i == 2 || i == 4)
    {
        return blockIndexInTexture + 1;
    }
    else
    {
        return blockIndexInTexture;
    }
}

bool BlockWorkbench::blockActivated(World*, int i, int j, int k, EntityPlayer* entityplayer)
{
    entityplayer->displayWorkbenchGUI(i, j, k);
    return true;
}

} // namespace RevisionEngine
