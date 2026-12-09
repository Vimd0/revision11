#include "world/level/block/BlockRedstoneOre.h"

#include "util/Random.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"

namespace RevisionEngine
{

BlockRedstoneOre::BlockRedstoneOre(int i, int j, bool flag) : Block(i, j, Material::rock)
{
    if (flag)
    {
        setTickOnLoad(true);
    }
    glowing = flag;
}

int BlockRedstoneOre::tickRate()
{
    return 30;
}

int BlockRedstoneOre::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return Item::redstone->shiftedIndex;
}

int BlockRedstoneOre::quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random)
{
    return quantityDropped(random) + random.nextInt(i + 1);
}

int BlockRedstoneOre::quantityDropped(RevisionEngine::util::Random& random)
{
    return 4 + random.nextInt(2);
}

ItemStack* BlockRedstoneOre::createStackedBlock(int i)
{
    (void)i;
    return new ItemStack(Block::oreRedstone);
}

void BlockRedstoneOre::dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1)
{
    Block::dropBlockAsItemWithChance(world, i, j, k, l, f, i1);

    if (idDropped(l, *world->rand, i1) != blockID)
    {
        const int j1 = 1 + world->rand->nextInt(5);
        dropXpOnBlockBreak(world, i, j, k, j1);
    }
}

void BlockRedstoneOre::onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    glow(world, i, j, k);
    Block::onBlockClicked(world, i, j, k, entityplayer);
}

void BlockRedstoneOre::onEntityWalking(World* world, int i, int j, int k, Entity* entity)
{
    glow(world, i, j, k);
    Block::onEntityWalking(world, i, j, k, entity);
}

bool BlockRedstoneOre::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    glow(world, i, j, k);
    return Block::blockActivated(world, i, j, k, entityplayer);
}

void BlockRedstoneOre::glow(World* world, int i, int j, int k)
{
    sparkle(world, i, j, k);
    if (blockID == Block::oreRedstone->blockID)
    {
        world->setBlockWithNotify(i, j, k, Block::oreRedstoneGlowing->blockID);
    }
}

void BlockRedstoneOre::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random&)
{
    if (blockID == Block::oreRedstoneGlowing->blockID)
    {
        world->setBlockWithNotify(i, j, k, Block::oreRedstone->blockID);
    }
}

void BlockRedstoneOre::randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    (void)random;
    if (glowing)
    {
        sparkle(world, i, j, k);
    }
}

void BlockRedstoneOre::sparkle(World* world, int i, int j, int k)
{
    RevisionEngine::util::Random* random = world->rand;
    double d = 0.0625;
    for (int l = 0; l < 6; l++)
    {
        double d1 = (float)i + random->nextFloat();
        double d2 = (float)j + random->nextFloat();
        double d3 = (float)k + random->nextFloat();
        if (l == 0 && !world->isBlockOpaqueCube(i, j + 1, k))
        {
            d2 = (double)(j + 1) + d;
        }
        if (l == 1 && !world->isBlockOpaqueCube(i, j - 1, k))
        {
            d2 = (double)(j + 0) - d;
        }
        if (l == 2 && !world->isBlockOpaqueCube(i, j, k + 1))
        {
            d3 = (double)(k + 1) + d;
        }
        if (l == 3 && !world->isBlockOpaqueCube(i, j, k - 1))
        {
            d3 = (double)(k + 0) - d;
        }
        if (l == 4 && !world->isBlockOpaqueCube(i + 1, j, k))
        {
            d1 = (double)(i + 1) + d;
        }
        if (l == 5 && !world->isBlockOpaqueCube(i - 1, j, k))
        {
            d1 = (double)(i + 0) - d;
        }
        if (d1 < (double)i || d1 > (double)(i + 1) || d2 < 0.0 || d2 > (double)(j + 1) || d3 < (double)k || d3 > (double)(k + 1))
        {
            world->spawnParticle("reddust", d1, d2, d3, 0.0, 0.0, 0.0);
        }
    }
}

} // namespace RevisionEngine
