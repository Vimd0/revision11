#include "world/level/block/BlockBed.h"

#include "world/level/chunk/ChunkCoordinates.h"
#include "world/Direction.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/IBlockAccess.h"
#include "world/item/Item.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"
#include "util/Random.h"

namespace RevisionEngine
{

BlockBed::BlockBed(int i) : Block(i, 134, Material::cloth)
{
    setBounds();
}

bool BlockBed::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (world->multiplayerWorld)
    {
        return true;
    }
    int l = world->getBlockMetadata(i, j, k);
    if (!isBlockFootOfBed(l))
    {
        int i1 = getDirectionFromMetadata(l);
        i += headBlockToFootBlockMap[i1][0];
        k += headBlockToFootBlockMap[i1][1];
        if (world->getBlockId(i, j, k) != blockID)
        {
            return true;
        }
        l = world->getBlockMetadata(i, j, k);
    }
    if (!world->worldProvider->canRespawnHere())
    {
        double d = (double)i + 0.5;
        double d1 = (double)j + 0.5;
        double d2 = (double)k + 0.5;
        world->setBlockWithNotify(i, j, k, 0);
        int j1 = getDirectionFromMetadata(l);
        i += headBlockToFootBlockMap[j1][0];
        k += headBlockToFootBlockMap[j1][1];
        if (world->getBlockId(i, j, k) == blockID)
        {
            world->setBlockWithNotify(i, j, k, 0);
            d = (d + (double)i + 0.5) / 2.0;
            d1 = (d1 + (double)j + 0.5) / 2.0;
            d2 = (d2 + (double)k + 0.5) / 2.0;
        }
        (void)d;
        (void)d1;
        (void)d2;
        world->newExplosion(nullptr, (double)i + 0.5, (double)j + 0.5, (double)k + 0.5, 5.0f, true);
        return true;
    }
    if (isBedOccupied(l))
    {
        EntityPlayer* entityplayer1 = nullptr;
        for (EntityPlayer* entityplayer2 : world->playerEntities)
        {
            if (entityplayer2->isPlayerSleeping())
            {
                ChunkCoordinates* chunkcoordinates = entityplayer2->bedChunkCoordinates;
                if (chunkcoordinates != nullptr && chunkcoordinates->posX == i && chunkcoordinates->posY == j && chunkcoordinates->posZ == k)
                {
                    entityplayer1 = entityplayer2;
                }
            }
        }
        if (entityplayer1 == nullptr)
        {
            setBedOccupied(world, i, j, k, false);
        }
        else
        {
            entityplayer->addChatMessage("tile.bed.occupied");
            return true;
        }
    }
    EnumStatus enumstatus = entityplayer->sleepInBedAt(i, j, k);
    if (enumstatus == EnumStatus::OK)
    {
        setBedOccupied(world, i, j, k, true);
        return true;
    }
    if (enumstatus == EnumStatus::NOT_POSSIBLE_NOW)
    {
        entityplayer->addChatMessage("tile.bed.noSleep");
    }
    else if (enumstatus == EnumStatus::NOT_SAFE)
    {
        entityplayer->addChatMessage("tile.bed.notSafe");
    }
    return true;
}

int BlockBed::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (i == 0)
    {
        return Block::planks->blockIndexInTexture;
    }
    int k = getDirectionFromMetadata(j);
    int l = Direction::bedDirection[k][i];
    if (isBlockFootOfBed(j))
    {
        if (l == 2)
        {
            return blockIndexInTexture + 2 + 16;
        }
        if (l == 5 || l == 4)
        {
            return blockIndexInTexture + 1 + 16;
        }
        else
        {
            return blockIndexInTexture + 1;
        }
    }
    if (l == 3)
    {
        return (blockIndexInTexture - 1) + 16;
    }
    if (l == 5 || l == 4)
    {
        return blockIndexInTexture + 16;
    }
    else
    {
        return blockIndexInTexture;
    }
}

int BlockBed::getRenderType()
{
    return 14;
}

bool BlockBed::renderAsNormalBlock()
{
    return false;
}

bool BlockBed::isOpaqueCube()
{
    return false;
}

int BlockBed::idDropped(int i, RevisionEngine::util::Random& random, int j)
{
    (void)random;
    (void)j;
    if (isBlockFootOfBed(i))
    {
        return 0;
    }
    else
    {
        return Item::bed->shiftedIndex;
    }
}

void BlockBed::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    (void)l;
    int i1 = world->getBlockMetadata(i, j, k);
    int j1 = getDirectionFromMetadata(i1);
    if (isBlockFootOfBed(i1))
    {
        if (world->getBlockId(i - headBlockToFootBlockMap[j1][0], j, k - headBlockToFootBlockMap[j1][1]) != blockID)
        {
            world->setBlockWithNotify(i, j, k, 0);
        }
    }
    else if (world->getBlockId(i + headBlockToFootBlockMap[j1][0], j, k + headBlockToFootBlockMap[j1][1]) != blockID)
    {
        world->setBlockWithNotify(i, j, k, 0);
        if (!world->multiplayerWorld)
        {
            dropBlockAsItem(world, i, j, k, i1, 0);
        }
    }
}

void BlockBed::dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1)
{
    (void)i1;
    // never drop the foot half, and no fortune.
    if (!isBlockFootOfBed(l))
    {
        Block::dropBlockAsItemWithChance(world, i, j, k, l, f, 0);
    }
}

int BlockBed::getMobilityFlag()
{
    return 1;
}

int BlockBed::getDirectionFromMetadata(int i)
{
    return i & 3;
}

bool BlockBed::isBlockFootOfBed(int i)
{
    return (i & 8) != 0;
}

bool BlockBed::isBedOccupied(int i)
{
    return (i & 4) != 0;
}

void BlockBed::setBedOccupied(World* world, int i, int j, int k, bool flag)
{
    int l = world->getBlockMetadata(i, j, k);
    if (flag)
    {
        l |= 4;
    }
    else
    {
        l &= -5;
    }
    world->setBlockMetadataWithNotify(i, j, k, l);
}

ChunkCoordinates* BlockBed::getNearestEmptyChunkCoordinates(World* world, int i, int j, int k, int l)
{
    int i1 = world->getBlockMetadata(i, j, k);
    int j1 = getDirectionFromMetadata(i1);
    for (int k1 = 0; k1 <= 1; k1++)
    {
        int l1 = i - headBlockToFootBlockMap[j1][0] * k1 - 1;
        int i2 = k - headBlockToFootBlockMap[j1][1] * k1 - 1;
        int j2 = l1 + 2;
        int k2 = i2 + 2;
        for (int l2 = l1; l2 <= j2; l2++)
        {
            for (int i3 = i2; i3 <= k2; i3++)
            {
                if (!world->isBlockNormalCube(l2, j - 1, i3) || !world->isAirBlock(l2, j, i3) || !world->isAirBlock(l2, j + 1, i3))
                {
                    continue;
                }
                if (l > 0)
                {
                    l--;
                }
                else
                {
                    return new ChunkCoordinates(l2, j, i3);
                }
            }
        }
    }
    return nullptr;
}

void BlockBed::setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k)
{
    (void)iblockaccess;
    (void)i;
    (void)j;
    (void)k;
    setBounds();
}

void BlockBed::setBounds()
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.5625f, 1.0f);
}

} // namespace RevisionEngine
