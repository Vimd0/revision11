#include "world/level/block/BlockRedstoneRepeater.h"

#include "world/level/block/Block.h"
#include "world/entity/EntityLiving.h"
#include "world/level/IBlockAccess.h"
#include "world/item/Item.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <algorithm>

namespace RevisionEngine
{

const double BlockRedstoneRepeater::repeaterTorchOffset[4] = { -0.0625, 0.0625, 0.1875, 0.3125 };
const int BlockRedstoneRepeater::repeaterState[4] = { 1, 2, 3, 4 };

BlockRedstoneRepeater::BlockRedstoneRepeater(int i, bool flag) : Block(i, 6, Material::circuits), isRepeaterPowered(flag)
{
    setBlockBounds(0.0f, 0.0f, 0.0f, 1.0f, 0.125f, 1.0f);
}

bool BlockRedstoneRepeater::renderAsNormalBlock()
{
    return false;
}

bool BlockRedstoneRepeater::canPlaceBlockAt(World* world, int i, int j, int k)
{
    if (!world->isBlockNormalCube(i, j - 1, k))
    {
        return false;
    }
    else
    {
        return Block::canPlaceBlockAt(world, i, j, k);
    }
}

bool BlockRedstoneRepeater::canBlockStay(World* world, int i, int j, int k)
{
    if (!world->isBlockNormalCube(i, j - 1, k))
    {
        return false;
    }
    else
    {
        return Block::canBlockStay(world, i, j, k);
    }
}

void BlockRedstoneRepeater::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random&)
{
    int l = world->getBlockMetadata(i, j, k);
    bool flag = ignoreTick(world, i, j, k, l);
    if (isRepeaterPowered && !flag)
    {
        world->setBlockAndMetadataWithNotify(i, j, k, Block::redstoneRepeaterIdle->blockID, l);
    }
    else if (!isRepeaterPowered)
    {
        world->setBlockAndMetadataWithNotify(i, j, k, Block::redstoneRepeaterActive->blockID, l);
        if (!flag)
        {
            int i1 = (l & 0xc) >> 2;
            world->scheduleBlockUpdate(i, j, k, Block::redstoneRepeaterActive->blockID, repeaterState[i1] * 2);
        }
    }
}

int BlockRedstoneRepeater::getBlockTextureFromSideAndMetadata(int i, int j)
{
    (void)j;
    if (i == 0)
    {
        return !isRepeaterPowered ? 115 : 99;
    }
    if (i == 1)
    {
        return !isRepeaterPowered ? 131 : 147;
    }
    else
    {
        return 5;
    }
}

bool BlockRedstoneRepeater::shouldSideBeRendered(IBlockAccess*, int, int, int, int l)
{
    return l != 0 && l != 1;
}

int BlockRedstoneRepeater::getRenderType()
{
    return 15;
}

int BlockRedstoneRepeater::getBlockTextureFromSide(int i)
{
    return getBlockTextureFromSideAndMetadata(i, 0);
}

bool BlockRedstoneRepeater::isIndirectlyPoweringTo(World* world, int i, int j, int k, int l)
{
    return isPoweringTo(world, i, j, k, l);
}

bool BlockRedstoneRepeater::isPoweringTo(World* world, int i, int j, int k, int l)
{
    if (!isRepeaterPowered)
    {
        return false;
    }
    int i1 = world->getBlockMetadata(i, j, k) & 3;
    if (i1 == 0 && l == 3)
    {
        return true;
    }
    if (i1 == 1 && l == 4)
    {
        return true;
    }
    if (i1 == 2 && l == 2)
    {
        return true;
    }
    return i1 == 3 && l == 5;
}

void BlockRedstoneRepeater::onNeighborBlockChange(World* world, int i, int j, int k, int)
{
    if (!canBlockStay(world, i, j, k))
    {
        dropBlockAsItem(world, i, j, k, world->getBlockMetadata(i, j, k), 0);
        world->setBlockWithNotify(i, j, k, 0);
        return;
    }
    int i1 = world->getBlockMetadata(i, j, k);
    bool flag = ignoreTick(world, i, j, k, i1);
    int j1 = (i1 & 0xc) >> 2;
    if (isRepeaterPowered && !flag)
    {
        world->scheduleBlockUpdate(i, j, k, blockID, repeaterState[j1] * 2);
    }
    else if (!isRepeaterPowered && flag)
    {
        world->scheduleBlockUpdate(i, j, k, blockID, repeaterState[j1] * 2);
    }
}

int BlockRedstoneRepeater::getInputSignal(IBlockAccess* iblockaccess, int i, int j, int k, int l) const
{
    const int i1 = l & 3;
    auto signal = [iblockaccess](int x, int y, int z) -> int
    {
        const int id = iblockaccess->getBlockId(x, y, z);
        if (id == Block::redstoneWire->blockID)
        {
            return iblockaccess->getBlockMetadata(x, y, z);
        }
        if (id == Block::redstoneRepeaterIdle->blockID || id == Block::redstoneRepeaterActive->blockID)
        {
            const BlockRedstoneRepeater* repeater = static_cast<const BlockRedstoneRepeater*>(Block::blocksList[static_cast<std::size_t>(id)]);
            return repeater->isRepeaterPowered ? 15 : 0;
        }
        return 0;
    };
    switch (i1)
    {
        // Java 1.5.2 BlockRedstoneLogic.func_94482_f: facing north/south
        // (0/2) samples the X axis, facing west/east (1/3) samples Z.
        case 0:
        case 2:
            return std::max(signal(i - 1, j, k), signal(i + 1, j, k));
        case 1:
        case 3:
            return std::max(signal(i, j, k - 1), signal(i, j, k + 1));
    }
    return 0;
}

bool BlockRedstoneRepeater::ignoreTick(World* world, int i, int j, int k, int l)
{
    int i1 = l & 3;
    switch (i1)
    {
        case 0:
            return world->isBlockIndirectlyProvidingPowerTo(i, j, k + 1, 3) || world->getBlockId(i, j, k + 1) == Block::redstoneWire->blockID && world->getBlockMetadata(i, j, k + 1) > 0;
        case 2:
            return world->isBlockIndirectlyProvidingPowerTo(i, j, k - 1, 2) || world->getBlockId(i, j, k - 1) == Block::redstoneWire->blockID && world->getBlockMetadata(i, j, k - 1) > 0;
        case 3:
            return world->isBlockIndirectlyProvidingPowerTo(i + 1, j, k, 5) || world->getBlockId(i + 1, j, k) == Block::redstoneWire->blockID && world->getBlockMetadata(i + 1, j, k) > 0;
        case 1:
            return world->isBlockIndirectlyProvidingPowerTo(i - 1, j, k, 4) || world->getBlockId(i - 1, j, k) == Block::redstoneWire->blockID && world->getBlockMetadata(i - 1, j, k) > 0;
    }
    return false;
}

bool BlockRedstoneRepeater::blockActivated(World* world, int i, int j, int k, EntityPlayer*)
{
    int l = world->getBlockMetadata(i, j, k);
    int i1 = (l & 0xc) >> 2;
    i1 = (i1 + 1) << 2 & 0xc;
    world->setBlockMetadataWithNotify(i, j, k, i1 | l & 3);
    return true;
}

bool BlockRedstoneRepeater::canProvidePower()
{
    return true;
}

void BlockRedstoneRepeater::onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving)
{
    int l = ((RevisionEngine::util::MathHelper::floor_double((double)((entityliving->rotationYaw * 4.0f) / 360.0f) + 0.5) & 3) + 2) % 4;
    world->setBlockMetadataWithNotify(i, j, k, l);
    bool flag = ignoreTick(world, i, j, k, l);
    if (flag)
    {
        world->scheduleBlockUpdate(i, j, k, blockID, 1);
    }
}

void BlockRedstoneRepeater::onBlockAdded(World* world, int i, int j, int k)
{
    world->notifyBlocksOfNeighborChange(i + 1, j, k, blockID);
    world->notifyBlocksOfNeighborChange(i - 1, j, k, blockID);
    world->notifyBlocksOfNeighborChange(i, j, k + 1, blockID);
    world->notifyBlocksOfNeighborChange(i, j, k - 1, blockID);
    world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
    world->notifyBlocksOfNeighborChange(i, j + 1, k, blockID);
}

void BlockRedstoneRepeater::onBlockDestroyedByPlayer(World* world, int i, int j, int k, int l)
{
    if (isRepeaterPowered)
    {
        world->notifyBlocksOfNeighborChange(i, j + 1, k, blockID);
    }
    Block::onBlockDestroyedByPlayer(world, i, j, k, l);
}

bool BlockRedstoneRepeater::isOpaqueCube()
{
    return false;
}

int BlockRedstoneRepeater::idDropped(int, RevisionEngine::util::Random&, int)
{
    return Item::redstoneRepeater->shiftedIndex;
}

void BlockRedstoneRepeater::randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    if (!isRepeaterPowered)
    {
        return;
    }
    int l = world->getBlockMetadata(i, j, k);
    double d = (double)((float)i + 0.5f) + (double)(random.nextFloat() - 0.5f) * 0.20000000000000001;
    double d1 = (double)((float)j + 0.4f) + (double)(random.nextFloat() - 0.5f) * 0.20000000000000001;
    double d2 = (double)((float)k + 0.5f) + (double)(random.nextFloat() - 0.5f) * 0.20000000000000001;
    double d3 = 0.0;
    double d4 = 0.0;
    if (random.nextInt(2) == 0)
    {
        switch (l & 3)
        {
            case 0:
                d4 = -0.3125;
                break;
            case 2:
                d4 = 0.3125;
                break;
            case 3:
                d3 = -0.3125;
                break;
            case 1:
                d3 = 0.3125;
                break;
        }
    }
    else
    {
        int i1 = (l & 0xc) >> 2;
        switch (l & 3)
        {
            case 0:
                d4 = repeaterTorchOffset[i1];
                break;
            case 2:
                d4 = -repeaterTorchOffset[i1];
                break;
            case 3:
                d3 = repeaterTorchOffset[i1];
                break;
            case 1:
                d3 = -repeaterTorchOffset[i1];
                break;
        }
    }
    world->spawnParticle("reddust", d + d3, d1, d2 + d4, 0.0, 0.0, 0.0);
}

} // namespace RevisionEngine
