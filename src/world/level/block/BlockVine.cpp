#include "world/level/block/BlockVine.h"

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/block/Block.h"
#include "world/Direction.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/IBlockAccess.h"
#include "world/item/Item.h"
#include "world/item/ItemShears.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "stats/StatList.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "world/level/biome/BiomePalette.h"
#include "world/level/ColorizerFoliage.h"
#include "util/Random.h"

#include <algorithm>

namespace RevisionEngine
{

BlockVine::BlockVine(int i) : Block(i, 143, Material::vine)
{
    setTickOnLoad(true);
}

void BlockVine::setBlockBoundsForItemRender()
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
}

void BlockVine::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    int l = iblockaccess->getBlockMetadata(i, j, k);
    float f = 1.0f;
    float f1 = 1.0f;
    float f2 = 1.0f;
    float f3 = 0.0f;
    float f4 = 0.0f;
    float f5 = 0.0f;
    bool flag = l > 0;
    if ((l & 2) != 0)
    {
        f3 = std::max(f3, 0.0625f);
        f = 0.0f;
        f1 = 0.0f;
        f4 = 1.0f;
        f2 = 0.0f;
        f5 = 1.0f;
        flag = true;
    }
    if ((l & 8) != 0)
    {
        f = std::min(f, 0.9375f);
        f3 = 1.0f;
        f1 = 0.0f;
        f4 = 1.0f;
        f2 = 0.0f;
        f5 = 1.0f;
        flag = true;
    }
    if ((l & 4) != 0)
    {
        f5 = std::max(f5, 0.0625f);
        f2 = 0.0f;
        f = 0.0f;
        f3 = 1.0f;
        f1 = 0.0f;
        f4 = 1.0f;
        flag = true;
    }
    if ((l & 1) != 0)
    {
        f2 = std::min(f2, 0.9375f);
        f5 = 1.0f;
        f = 0.0f;
        f3 = 1.0f;
        f1 = 0.0f;
        f4 = 1.0f;
        flag = true;
    }
    if (!flag && canBePlacedOn(iblockaccess->getBlockId(i, j + 1, k)))
    {
        f1 = std::min(f1, 0.9375f);
        f4 = 1.0f;
        f = 0.0f;
        f3 = 1.0f;
        f2 = 0.0f;
        f5 = 1.0f;
    }
    setBlockBounds(f, f1, f2, f3, f4, f5);
}

int BlockVine::getRenderType()
{
    return 20;
}

bool BlockVine::isOpaqueCube()
{
    return false;
}

bool BlockVine::renderAsNormalBlock()
{
    return false;
}

RevisionEngine::util::AxisAlignedBB* BlockVine::getCollisionBoundingBoxFromPool(World* /*world*/, int /*i*/, int /*j*/, int /*k*/)
{
    return nullptr;
}

bool BlockVine::canPlaceBlockOnSide(World* world, int i, int j, int k, int l)
{
    switch (l)
    {
        default:
            return false;

        case 1:
            return canBePlacedOn(world->getBlockId(i, j + 1, k));

        case 2:
            return canBePlacedOn(world->getBlockId(i, j, k + 1));

        case 3:
            return canBePlacedOn(world->getBlockId(i, j, k - 1));

        case 5:
            return canBePlacedOn(world->getBlockId(i - 1, j, k));

        case 4:
            return canBePlacedOn(world->getBlockId(i + 1, j, k));
    }
}

bool BlockVine::canBePlacedOn(int i)
{
    if (i == 0)
    {
        return false;
    }
    Block* block = Block::blocksList[i];
    return block->renderAsNormalBlock() && block->blockMaterial->getIsSolid();
}

bool BlockVine::canVineStay(World* world, int i, int j, int k)
{
    int l = world->getBlockMetadata(i, j, k);
    int i1 = l;
    if (i1 > 0)
    {
        for (int j1 = 0; j1 <= 3; j1++)
        {
            int k1 = 1 << j1;
            if ((l & k1) != 0 && !canBePlacedOn(world->getBlockId(i + Direction::field_35871_a[j1], j, k + Direction::field_35870_b[j1])) && (world->getBlockId(i, j + 1, k) != blockID || (world->getBlockMetadata(i, j + 1, k) & k1) == 0))
            {
                i1 &= ~k1;
            }
        }
    }
    if (i1 == 0 && !canBePlacedOn(world->getBlockId(i, j + 1, k)))
    {
        return false;
    }
    if (i1 != l)
    {
        world->setBlockMetadataWithNotify(i, j, k, i1);
    }
    return true;
}

int BlockVine::getBlockColor()
{
    return RevisionEngine::util::ColorizerFoliage::getFoliageColorBasic();
}

int BlockVine::getRenderColor(int i)
{
    (void)i;
    return RevisionEngine::util::ColorizerFoliage::getFoliageColorBasic();
}

int BlockVine::colorMultiplier(IBlockAccess* iblockaccess, int i, int j, int k)
{
    if (RevisionEngine::util::BiomePalette::usePocketPalette())
    {
        return RevisionEngine::util::BiomePalette::FOLIAGE;
    }
    return iblockaccess->getWorldChunkManager()->getBiomeGenAt(i, k)->getFoliageColorAtCoords(iblockaccess, i, j, k);
}

void BlockVine::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    if (!world->multiplayerWorld && !canVineStay(world, i, j, k))
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
    }
}

void BlockVine::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& /*random*/)
{
    if (!world->multiplayerWorld && world->rand->nextInt(4) == 0)
    {
        char byte0 = 4;
        int l = 5;
        bool flag = false;
        int i1;
        for (i1 = i - byte0; i1 <= i + byte0; i1++)
        {
            for (int j1 = k - byte0; j1 <= k + byte0; j1++)
            {
                for (int l1 = j - 1; l1 <= j + 1; l1++)
                {
                    if (world->getBlockId(i1, l1, j1) == blockID && --l <= 0)
                    {
                        flag = true;
                        goto scanDone;
                    }
                }
            }
        }
    scanDone:
        i1 = world->getBlockMetadata(i, j, k);
        int k1 = world->rand->nextInt(6);
        int i2 = Direction::field_35869_d[k1];
        if (k1 == 1 && j < world->worldHeight - 1 && world->isAirBlock(i, j + 1, k))
        {
            if (flag)
            {
                return;
            }
            int j2 = world->rand->nextInt(16) & i1;
            if (j2 > 0)
            {
                for (int i3 = 0; i3 <= 3; i3++)
                {
                    if (!canBePlacedOn(world->getBlockId(i + Direction::field_35871_a[i3], j + 1, k + Direction::field_35870_b[i3])))
                    {
                        j2 &= ~(1 << i3);
                    }
                }
                if (j2 > 0)
                {
                    world->setBlockAndMetadataWithNotify(i, j + 1, k, blockID, j2);
                }
            }
        }
        else if (k1 >= 2 && k1 <= 5 && (i1 & (1 << i2)) == 0)
        {
            if (flag)
            {
                return;
            }
            int k2 = world->getBlockId(i + Direction::field_35871_a[i2], j, k + Direction::field_35870_b[i2]);
            if (k2 == 0 || Block::blocksList[k2] == nullptr)
            {
                int j3 = (i2 + 1) & 3;
                int i4 = (i2 + 3) & 3;
                if ((i1 & (1 << j3)) != 0 && canBePlacedOn(world->getBlockId(i + Direction::field_35871_a[i2] + Direction::field_35871_a[j3], j, k + Direction::field_35870_b[i2] + Direction::field_35870_b[j3])))
                {
                    world->setBlockAndMetadataWithNotify(i + Direction::field_35871_a[i2], j, k + Direction::field_35870_b[i2], blockID, 1 << j3);
                }
                else if ((i1 & (1 << i4)) != 0 && canBePlacedOn(world->getBlockId(i + Direction::field_35871_a[i2] + Direction::field_35871_a[i4], j, k + Direction::field_35870_b[i2] + Direction::field_35870_b[i4])))
                {
                    world->setBlockAndMetadataWithNotify(i + Direction::field_35871_a[i2], j, k + Direction::field_35870_b[i2], blockID, 1 << i4);
                }
                else if ((i1 & (1 << j3)) != 0 && world->isAirBlock(i + Direction::field_35871_a[i2] + Direction::field_35871_a[j3], j, k + Direction::field_35870_b[i2] + Direction::field_35870_b[j3]) && canBePlacedOn(world->getBlockId(i + Direction::field_35871_a[j3], j, k + Direction::field_35870_b[j3])))
                {
                    world->setBlockAndMetadataWithNotify(i + Direction::field_35871_a[i2] + Direction::field_35871_a[j3], j, k + Direction::field_35870_b[i2] + Direction::field_35870_b[j3], blockID, 1 << ((i2 + 2) & 3));
                }
                else if ((i1 & (1 << i4)) != 0 && world->isAirBlock(i + Direction::field_35871_a[i2] + Direction::field_35871_a[i4], j, k + Direction::field_35870_b[i2] + Direction::field_35870_b[i4]) && canBePlacedOn(world->getBlockId(i + Direction::field_35871_a[i4], j, k + Direction::field_35870_b[i4])))
                {
                    world->setBlockAndMetadataWithNotify(i + Direction::field_35871_a[i2] + Direction::field_35871_a[i4], j, k + Direction::field_35870_b[i2] + Direction::field_35870_b[i4], blockID, 1 << ((i2 + 2) & 3));
                }
                else if (canBePlacedOn(world->getBlockId(i + Direction::field_35871_a[i2], j + 1, k + Direction::field_35870_b[i2])))
                {
                    world->setBlockAndMetadataWithNotify(i + Direction::field_35871_a[i2], j, k + Direction::field_35870_b[i2], blockID, 0);
                }
            }
            else if (Block::blocksList[k2]->blockMaterial->getIsOpaque() && Block::blocksList[k2]->renderAsNormalBlock())
            {
                world->setBlockMetadataWithNotify(i, j, k, i1 | 1 << i2);
            }
        }
        else if (j > 1)
        {
            int l2 = world->getBlockId(i, j - 1, k);
            if (l2 == 0)
            {
                int k3 = world->rand->nextInt(16) & i1;
                if (k3 > 0)
                {
                    world->setBlockAndMetadataWithNotify(i, j - 1, k, blockID, k3);
                }
            }
            else if (l2 == blockID)
            {
                int l3 = world->rand->nextInt(16) & i1;
                int j4 = world->getBlockMetadata(i, j - 1, k);
                if (j4 != (j4 | l3))
                {
                    world->setBlockMetadataWithNotify(i, j - 1, k, j4 | l3);
                }
            }
        }
    }
}

void BlockVine::onBlockPlaced(World* world, int i, int j, int k, int l)
{
    char byte0 = 0;
    switch (l)
    {
        case 2:
            byte0 = 1;
            break;

        case 3:
            byte0 = 4;
            break;

        case 4:
            byte0 = 8;
            break;

        case 5:
            byte0 = 2;
            break;
    }
    if (byte0 != 0)
    {
        world->setBlockMetadataWithNotify(i, j, k, byte0);
    }
}

int BlockVine::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)i;
    (void)random;
    (void)j;
    return 0;
}

int BlockVine::quantityDropped(RevisionEngine::util::Random& random)
{
    (void)random;
    return 0;
}

void BlockVine::harvestBlock(World* world, EntityPlayer* entityplayer, int i, int j, int k, int l)
{
    ItemStack* itemstack = entityplayer->getCurrentEquippedItem();
    if (!world->multiplayerWorld && itemstack != nullptr && itemstack->itemID == Item::shears->shiftedIndex)
    {
        entityplayer->addStat(StatList::mineBlockStatArray[blockID], 1);
        dropBlockAsItem_do(world, i, j, k, new ItemStack((Block*)Block::vine, 1, 0));
    }
    else
    {
        Block::harvestBlock(world, entityplayer, i, j, k, l);
    }
}

} // namespace RevisionEngine