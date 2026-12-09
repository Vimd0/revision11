#include "world/level/block/BlockTallGrass.h"

#include "world/level/biome/BiomeGenBase.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/IBlockAccess.h"
#include "world/item/Item.h"
#include "world/item/ItemShears.h"
#include "world/item/ItemStack.h"
#include "stats/StatList.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "world/level/biome/BiomePalette.h"
#include "world/level/ColorizerFoliage.h"
#include "world/level/ColorizerGrass.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockTallGrass::BlockTallGrass(int i, int j) : BlockFlower(i, j)
{
    float f = 0.4f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, 0.8f, 0.5f + f);
}

int BlockTallGrass::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)i;
    if (j == 1)
    {
        return blockIndexInTexture;
    }
    if (j == 2)
    {
        return blockIndexInTexture + 16 + 1;
    }
    if (j == 0)
    {
        return blockIndexInTexture + 16;
    }
    else
    {
        return blockIndexInTexture;
    }
}

int BlockTallGrass::getBlockColor()
{
    if (RevisionEngine::util::BiomePalette::usePocketPalette())
    {
        return RevisionEngine::util::BiomePalette::GRASS;
    }
    double d = 0.5;
    double d1 = 1.0;
    return RevisionEngine::util::ColorizerGrass::getGrassColor(d, d1);
}

int BlockTallGrass::getRenderColor(int i)
{
    if (i == 0)
    {
        return 0xffffff;
    }
    else
    {
        return RevisionEngine::util::ColorizerFoliage::getFoliageColorBasic();
    }
}

int BlockTallGrass::colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = iblockaccess->getBlockMetadata(i, j, k);
    if (l == 0)
    {
        return 0xffffff;
    }
    if (RevisionEngine::util::BiomePalette::usePocketPalette())
    {
        return RevisionEngine::util::BiomePalette::GRASS;
    }
    else
    {
        return iblockaccess->getWorldChunkManager()->getBiomeGenAt(i, k)->getGrassColorAtCoords(iblockaccess, i, j, k);
    }
}

int BlockTallGrass::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)j;
    if (random.nextInt(8) == 0)
    {
        return Item::seeds->shiftedIndex;
    }
    else
    {
        return -1;
    }
}

int BlockTallGrass::quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random)
{
    return 1 + random.nextInt(i * 2 + 1);
}

void BlockTallGrass::harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l)
{
    ItemStack* itemstack = entityplayer->getCurrentEquippedItem();
    if (!world->multiplayerWorld && itemstack != nullptr && itemstack->itemID == Item::shears->shiftedIndex)
    {
        entityplayer->addStat(StatList::mineBlockStatArray[blockID], 1);
        dropBlockAsItem_do(world, i, j, k, new ItemStack((Block*)Block::tallGrass, 1, l));
    }
    else
    {
        Block::harvestBlock(world, entityplayer, i, j, k, l);
    }
}

} // namespace RevisionEngine
