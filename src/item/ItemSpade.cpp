#include "item/ItemSpade.h"

#include "block/Block.h"
#include "block/BlockClay.h"
#include "block/BlockDirt.h"
#include "block/BlockFarmland.h"
#include "block/BlockGrass.h"
#include "block/BlockGravel.h"
#include "block/BlockMycelium.h"
#include "block/BlockSand.h"
#include "block/BlockSnow.h"
#include "block/BlockSnowBlock.h"
#include "block/BlockSoulSand.h"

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
