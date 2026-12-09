#include "world/item/ItemSpade.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockClay.h"
#include "world/level/block/BlockDirt.h"
#include "world/level/block/BlockFarmland.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/block/BlockGravel.h"
#include "world/level/block/BlockMycelium.h"
#include "world/level/block/BlockSand.h"
#include "world/level/block/BlockSnow.h"
#include "world/level/block/BlockSnowBlock.h"
#include "world/level/block/BlockSoulSand.h"

namespace RevisionEngine
{

std::vector<Block*> ItemSpade::blocksEffectiveAgainst{};

ItemSpade::ItemSpade(int i, EnumToolMaterial enumtoolmaterial) : ItemTool(i, 1, enumtoolmaterial, blocksEffectiveAgainst)
{
    if (blocksEffectiveAgainst.empty())
    {
        blocksEffectiveAgainst = {Block::grass, Block::dirt, Block::sand, Block::gravel, Block::snow, Block::blockSnow, Block::blockClay, Block::tilledField, Block::slowSand, Block::mycelium};
    }
}

bool ItemSpade::canHarvestBlock(Block* block)
{
    if (block == Block::snow)
    {
        return true;
    }
    return block == Block::blockSnow;
}

} // namespace RevisionEngine
