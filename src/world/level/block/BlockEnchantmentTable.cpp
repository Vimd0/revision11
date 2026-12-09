#include "world/level/block/BlockEnchantmentTable.h"

#include "world/level/block/Block.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/material/Material.h"
#include "world/level/block/entity/TileEntityEnchantmentTable.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockEnchantmentTable::BlockEnchantmentTable(int i) : BlockContainer(i, 166, Material::rock)
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.75f, 1.0f);
    setLightOpacity(0);
}

bool BlockEnchantmentTable::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (world->multiplayerWorld)
    {
        return true;
    }
    entityplayer->displayGUIEnchantment(i, j, k);
    return true;
}

bool BlockEnchantmentTable::renderAsNormalBlock()
{
    return false;
}

bool BlockEnchantmentTable::isOpaqueCube()
{
    return false;
}

int BlockEnchantmentTable::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)j;
    return getBlockTextureFromSide(i);
}

int BlockEnchantmentTable::getBlockTextureFromSide(int i)
{
    if (i == 0)
    {
        return blockIndexInTexture + 17;
    }
    if (i == 1)
    {
        return blockIndexInTexture;
    }
    else
    {
        return blockIndexInTexture + 16;
    }
}

void BlockEnchantmentTable::randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    BlockContainer::randomDisplayTick(world, i, j, k, random);
    for (int l = i - 2; l <= i + 2; l++)
    {
        for (int i1 = k - 2; i1 <= k + 2; i1++)
        {
            if (l > i - 2 && l < i + 2 && i1 == k - 1)
            {
                i1 = k + 2;
            }
            if (random.nextInt(16) != 0)
            {
                continue;
            }
            for (int j1 = j; j1 <= j + 1; j1++)
            {
                if (world->getBlockId(l, j1, i1) != Block::bookShelf->blockID)
                {
                    continue;
                }
                if (!world->isAirBlock((l - i) / 2 + i, j1, (i1 - k) / 2 + k))
                {
                    break;
                }
                world->spawnParticle("enchantmenttable", (double)i + 0.5, (double)j + 2.0, (double)k + 0.5, (double)((float)(l - i) + random.nextFloat()) - 0.5, (float)(j1 - j) - random.nextFloat() - 1.0f, (double)((float)(i1 - k) + random.nextFloat()) - 0.5);
            }
        }
    }
}

TileEntity* BlockEnchantmentTable::getBlockEntity()
{
    return new TileEntityEnchantmentTable();
}

} // namespace RevisionEngine
