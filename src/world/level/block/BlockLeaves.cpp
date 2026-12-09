#include "world/level/block/BlockLeaves.h"

#include "world/level/biome/BiomeGenBase.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/IBlockAccess.h"
#include "world/item/Item.h"
#include "world/item/ItemShears.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "stats/StatList.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "world/level/levelgen/WorldGenBeta.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/biome/BiomePalette.h"
#include "world/level/ColorizerFoliage.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockLeaves::BlockLeaves(int i, int j) : BlockLeavesBase(i, j, Material::leaves, false), baseIndexInPNG(j), adjacentTreeBlocks(nullptr)
{
    setTickOnLoad(true);
}

int BlockLeaves::getBlockColor()
{
    if (RevisionEngine::util::BiomePalette::usePocketPalette())
    {
        return RevisionEngine::util::BiomePalette::FOLIAGE;
    }
    double d = 0.5;
    double d1 = 1.0;
    return RevisionEngine::util::ColorizerFoliage::getFoliageColor(d, d1);
}

int BlockLeaves::getRenderColor(int i)
{
    if ((i & 1) == 1)
    {
        return RevisionEngine::util::ColorizerFoliage::getFoliageColorPine();
    }
    if ((i & 2) == 2)
    {
        return RevisionEngine::util::ColorizerFoliage::getFoliageColorBirch();
    }
    else
    {
        return RevisionEngine::util::ColorizerFoliage::getFoliageColorBasic();
    }
}

int BlockLeaves::colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = iblockaccess->getBlockMetadata(i, j, k);
    if (RevisionEngine::util::BiomePalette::usePocketPalette())
    {
        // Same global foliage palette the item/GUI path already uses.
        return getRenderColor(l);
    }
    if ((l & 1) == 1)
    {
        return RevisionEngine::util::ColorizerFoliage::getFoliageColorPine();
    }
    if ((l & 2) == 2)
    {
        return RevisionEngine::util::ColorizerFoliage::getFoliageColorBirch();
    }
    WorldChunkManager* manager = iblockaccess->getWorldChunkManager();
    if (dynamic_cast<WorldChunkManagerBeta*>(manager) != nullptr)
    {
        // b1.7.3's BlockLeaves samples one climate point; the 3x3 average is the Java 1.1 tint path.
        BiomeGenBase* biome = manager->getBiomeGenAt(i, k);
        return biome != nullptr ? biome->getFoliageColorAtCoords(iblockaccess, i, j, k) : getRenderColor(l);
    }
    int i1 = 0;
    int j1 = 0;
    int k1 = 0;
    for (int l1 = -1; l1 <= 1; l1++)
    {
        for (int i2 = -1; i2 <= 1; i2++)
        {
            int j2 = iblockaccess->getWorldChunkManager()->getBiomeGenAt(i + i2, k + l1)->getFoliageColorAtCoords(iblockaccess, i + i2, j, k + l1);
            i1 += (j2 & 0xff0000) >> 16;
            j1 += (j2 & 0xff00) >> 8;
            k1 += j2 & 0xff;
        }
    }
    return (i1 / 9 & 0xff) << 16 | (j1 / 9 & 0xff) << 8 | k1 / 9 & 0xff;
}

int BlockLeaves::quantityDropped(RevisionEngine::util::Random& random)
{
    return random.nextInt(20) != 0 ? 0 : 1;
}

int BlockLeaves::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Block::sapling->blockID;
}

bool BlockLeaves::isOpaqueCube()
{
    return !graphicsLevel;
}

int BlockLeaves::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)i;
    if ((j & 3) == 1)
    {
        return blockIndexInTexture + 80;
    }
    else
    {
        return blockIndexInTexture;
    }
}

void BlockLeaves::setGraphicsLevel(bool flag)
{
    graphicsLevel = flag;
    blockIndexInTexture = baseIndexInPNG + (flag ? 0 : 1);
}

int BlockLeaves::damageDropped(int i)
{
    return i & 3;
}

void BlockLeaves::onBlockRemoval(World* world, int i, int j, int k)
{
    int l = 1;
    int i1 = l + 1;
    if (world->checkChunksExist(i - i1, j - i1, k - i1, i + i1, j + i1, k + i1))
    {
        for (int j1 = -l; j1 <= l; j1++)
        {
            for (int k1 = -l; k1 <= l; k1++)
            {
                for (int l1 = -l; l1 <= l; l1++)
                {
                    int i2 = world->getBlockId(i + j1, j + k1, k + l1);
                    if (i2 == Block::leaves->blockID)
                    {
                        int j2 = world->getBlockMetadata(i + j1, j + k1, k + l1);
                        world->setBlockMetadata(i + j1, j + k1, k + l1, j2 | 8);
                    }
                }
            }
        }
    }
}

void BlockLeaves::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    (void)random;
    if (world->multiplayerWorld)
    {
        return;
    }
    int l = world->getBlockMetadata(i, j, k);
    const bool betaWorld = BetaContent::isBetaWorld(world);
    if ((l & 8) != 0 && (betaWorld || (l & 4) == 0))
    {
        char byte0 = 4;
        int i1 = byte0 + 1;
        char byte1 = 32;
        int j1 = byte1 * byte1;
        int k1 = byte1 / 2;
        if (adjacentTreeBlocks == nullptr)
        {
            adjacentTreeBlocks = new int[byte1 * byte1 * byte1]();
        }
        if (world->checkChunksExist(i - i1, j - i1, k - i1, i + i1, j + i1, k + i1))
        {
            for (int l1 = -byte0; l1 <= byte0; l1++)
            {
                for (int k2 = -byte0; k2 <= byte0; k2++)
                {
                    for (int i3 = -byte0; i3 <= byte0; i3++)
                    {
                        int k3 = world->getBlockId(i + l1, j + k2, k + i3);
                        if (k3 == Block::wood->blockID)
                        {
                            adjacentTreeBlocks[(l1 + k1) * j1 + (k2 + k1) * byte1 + (i3 + k1)] = 0;
                            continue;
                        }
                        if (k3 == Block::leaves->blockID)
                        {
                            adjacentTreeBlocks[(l1 + k1) * j1 + (k2 + k1) * byte1 + (i3 + k1)] = -2;
                        }
                        else
                        {
                            adjacentTreeBlocks[(l1 + k1) * j1 + (k2 + k1) * byte1 + (i3 + k1)] = -1;
                        }
                    }
                }
            }
            for (int i2 = 1; i2 <= 4; i2++)
            {
                for (int l2 = -byte0; l2 <= byte0; l2++)
                {
                    for (int j3 = -byte0; j3 <= byte0; j3++)
                    {
                        for (int l3 = -byte0; l3 <= byte0; l3++)
                        {
                            if (adjacentTreeBlocks[(l2 + k1) * j1 + (j3 + k1) * byte1 + (l3 + k1)] != i2 - 1)
                            {
                                continue;
                            }
                            if (adjacentTreeBlocks[((l2 + k1) - 1) * j1 + (j3 + k1) * byte1 + (l3 + k1)] == -2)
                            {
                                adjacentTreeBlocks[((l2 + k1) - 1) * j1 + (j3 + k1) * byte1 + (l3 + k1)] = i2;
                            }
                            if (adjacentTreeBlocks[(l2 + k1 + 1) * j1 + (j3 + k1) * byte1 + (l3 + k1)] == -2)
                            {
                                adjacentTreeBlocks[(l2 + k1 + 1) * j1 + (j3 + k1) * byte1 + (l3 + k1)] = i2;
                            }
                            if (adjacentTreeBlocks[(l2 + k1) * j1 + ((j3 + k1) - 1) * byte1 + (l3 + k1)] == -2)
                            {
                                adjacentTreeBlocks[(l2 + k1) * j1 + ((j3 + k1) - 1) * byte1 + (l3 + k1)] = i2;
                            }
                            if (adjacentTreeBlocks[(l2 + k1) * j1 + (j3 + k1 + 1) * byte1 + (l3 + k1)] == -2)
                            {
                                adjacentTreeBlocks[(l2 + k1) * j1 + (j3 + k1 + 1) * byte1 + (l3 + k1)] = i2;
                            }
                            if (adjacentTreeBlocks[(l2 + k1) * j1 + (j3 + k1) * byte1 + ((l3 + k1) - 1)] == -2)
                            {
                                adjacentTreeBlocks[(l2 + k1) * j1 + (j3 + k1) * byte1 + ((l3 + k1) - 1)] = i2;
                            }
                            if (adjacentTreeBlocks[(l2 + k1) * j1 + (j3 + k1) * byte1 + (l3 + k1 + 1)] == -2)
                            {
                                adjacentTreeBlocks[(l2 + k1) * j1 + (j3 + k1) * byte1 + (l3 + k1 + 1)] = i2;
                            }
                        }
                    }
                }
            }
        }
        int j2 = adjacentTreeBlocks[k1 * j1 + k1 * byte1 + k1];
        if (j2 >= 0)
        {
            world->setBlockMetadata(i, j, k, l & -9);
        }
        else
        {
            removeLeaves(world, i, j, k);
        }
    }
}

void BlockLeaves::removeLeaves(World* world, int i, int j, int k)
{
    dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
    world->setBlockWithNotify(i, j, k, 0);
}

void BlockLeaves::dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1)
{
    Block::dropBlockAsItemWithChance(world, i, j, k, l, f, i1);
    // Beta 1.7.3 leaves only drop saplings; apples came later.
    if (!BetaContent::isBetaWorld(world) && !world->multiplayerWorld && (l & 3) == 0 && world->rand->nextInt(200) == 0)
    {
        dropBlockAsItem_do(world, i, j, k, new ItemStack(Item::appleRed, 1, 0));
    }
}

void BlockLeaves::harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l)
{
    if (!world->multiplayerWorld && entityplayer->getCurrentEquippedItem() != nullptr && entityplayer->getCurrentEquippedItem()->itemID == Item::shears->shiftedIndex)
    {
        entityplayer->addStat(StatList::mineBlockStatArray[blockID], 1);
        dropBlockAsItem_do(world, i, j, k, new ItemStack(Block::leaves->blockID, 1, l & 3));
    }
    else
    {
        Block::harvestBlock(world, entityplayer, i, j, k, l);
    }
}

} // namespace RevisionEngine
