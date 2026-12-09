#include "world/level/block/BlockNetherStalk.h"

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/biome/BiomeGenHell.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"

namespace RevisionEngine
{

BlockNetherStalk::BlockNetherStalk(int i) : BlockFlower(i, 226)
{
    setTickOnLoad(true);
    float f = 0.5f;
    setBlockBounds(0.5f - f, 0.0f, 0.5f - f, 0.5f + f, 0.25f, 0.5f + f);
}

bool BlockNetherStalk::canThisPlantGrowOnThisBlockID(int i)
{
    return i == Block::slowSand->blockID;
}

void BlockNetherStalk::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    int l = world->getBlockMetadata(i, j, k);
    if (l < 3)
    {
        WorldChunkManager* worldchunkmanager = world->getWorldChunkManager();
        if (worldchunkmanager != nullptr)
        {
            BiomeGenBase* biomegenbase = worldchunkmanager->getBiomeGenAt(i, k);
            BiomeGenHell* biomegenhell = dynamic_cast<BiomeGenHell*>(biomegenbase);
            if (biomegenhell != nullptr && random.nextInt(15) == 0)
            {
                l++;
                world->setBlockMetadataWithNotify(i, j, k, l);
            }
        }
    }
    BlockFlower::updateTick(world, i, j, k, random);
}

int BlockNetherStalk::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)i;
    if (j >= 3)
    {
        return blockIndexInTexture + 2;
    }
    if (j > 0)
    {
        return blockIndexInTexture + 1;
    }
    else
    {
        return blockIndexInTexture;
    }
}

int BlockNetherStalk::getRenderType()
{
    return 6;
}

int BlockNetherStalk::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return 0;
}

void BlockNetherStalk::dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1)
{
    (void)f;
    if (world->multiplayerWorld)
    {
        return;
    }
    int j1 = 1;
    if (l >= 3)
    {
        j1 = 2 + world->rand->nextInt(3);
        if (i1 > 0)
        {
            j1 += world->rand->nextInt(i1 + 1);
        }
    }
    for (int k1 = 0; k1 < j1; k1++)
    {
        dropBlockAsItem_do(world, i, j, k, new ItemStack(Item::netherStalkSeeds));
    }
}

int BlockNetherStalk::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

} // namespace RevisionEngine
