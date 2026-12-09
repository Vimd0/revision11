#include "world/level/block/BlockIce.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/IBlockAccess.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"

namespace RevisionEngine
{

BlockIce::BlockIce(int i, int j) : BlockBreakable(i, j, Material::ice, false)
{
    slipperiness = 0.98f;
    setTickOnLoad(true);
}

int BlockIce::getRenderBlockPass()
{
    return 1;
}

int BlockIce::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

int BlockIce::getMobilityFlag()
{
    return 0;
}

bool BlockIce::shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l)
{
    // Java 1.5.2 BlockIce asks the breakable logic for the opposite face, so
    // touching ice blocks also cull their shared face instead of stacking it.
    return BlockBreakable::shouldSideBeRendered(iblockaccess, i, j, k, 1 - l);
}

void BlockIce::harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l)
{
    Block::harvestBlock(world, entityplayer, i, j, k, l);
    Material* material = world->getBlockMaterial(i, j - 1, k);
    if (material->getIsSolid() || material->getIsLiquid())
    {
        world->setBlockWithNotify(i, j, k, Block::waterMoving->blockID);
    }
}

void BlockIce::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    (void)random;
    if (world->getSavedLightValue(EnumSkyBlock::Block, i, j, k) > 11 - Block::lightOpacity[blockID])
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, Block::waterStill->blockID);
    }
}

ItemStack* BlockIce::createStackedBlock(int i)
{
    (void)i;
    return nullptr;
}

} // namespace RevisionEngine
