#include "world/level/block/BlockRedstoneTorch.h"

#include "world/level/IBlockAccess.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

std::vector<RedstoneUpdateInfo> BlockRedstoneTorch::torchUpdates;

BlockRedstoneTorch::BlockRedstoneTorch(int i, int j, bool flag) : BlockTorch(i, j)
{
    torchActive = flag;
    setTickOnLoad(true);
}

int BlockRedstoneTorch::getBlockTextureFromSideAndMetadata(int i, int j)
{
    if (i == 1)
    {
        return Block::redstoneWire->getBlockTextureFromSideAndMetadata(i, j);
    }
    return BlockTorch::getBlockTextureFromSideAndMetadata(i, j);
}

bool BlockRedstoneTorch::checkForBurnout(World* world, int i, int j, int k, bool flag)
{
    if (flag)
    {
        torchUpdates.push_back(RedstoneUpdateInfo(i, j, k, world->getWorldTime()));
    }
    int l = 0;
    for (int i1 = 0; i1 < (int)torchUpdates.size(); i1++)
    {
        const RedstoneUpdateInfo& redstoneupdateinfo = torchUpdates[i1];
        if (redstoneupdateinfo.x == i && redstoneupdateinfo.y == j && redstoneupdateinfo.z == k && ++l >= 8)
        {
            return true;
        }
    }
    return false;
}

int BlockRedstoneTorch::tickRate()
{
    return 2;
}

void BlockRedstoneTorch::onBlockAdded(World* world, int i, int j, int k)
{
    if (world->getBlockMetadata(i, j, k) == 0)
    {
        BlockTorch::onBlockAdded(world, i, j, k);
    }
    if (torchActive)
    {
        world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
        world->notifyBlocksOfNeighborChange(i, j + 1, k, blockID);
        world->notifyBlocksOfNeighborChange(i - 1, j, k, blockID);
        world->notifyBlocksOfNeighborChange(i + 1, j, k, blockID);
        world->notifyBlocksOfNeighborChange(i, j, k - 1, blockID);
        world->notifyBlocksOfNeighborChange(i, j, k + 1, blockID);
    }
}

void BlockRedstoneTorch::onBlockRemoval(World* world, int i, int j, int k)
{
    if (torchActive)
    {
        world->notifyBlocksOfNeighborChange(i, j - 1, k, blockID);
        world->notifyBlocksOfNeighborChange(i, j + 1, k, blockID);
        world->notifyBlocksOfNeighborChange(i - 1, j, k, blockID);
        world->notifyBlocksOfNeighborChange(i + 1, j, k, blockID);
        world->notifyBlocksOfNeighborChange(i, j, k - 1, blockID);
        world->notifyBlocksOfNeighborChange(i, j, k + 1, blockID);
    }
}

bool BlockRedstoneTorch::isPoweringTo(World* world, int i, int j, int k, int l)
{
    if (!torchActive)
    {
        return false;
    }
    int i1 = world->getBlockMetadata(i, j, k);
    if (i1 == 5 && l == 1)
    {
        return false;
    }
    if (i1 == 3 && l == 3)
    {
        return false;
    }
    if (i1 == 4 && l == 2)
    {
        return false;
    }
    if (i1 == 1 && l == 5)
    {
        return false;
    }
    return i1 != 2 || l != 4;
}

bool BlockRedstoneTorch::func_30002_h(World* world, int i, int j, int k)
{
    int l = world->getBlockMetadata(i, j, k);
    if (l == 5 && world->isBlockIndirectlyProvidingPowerTo(i, j - 1, k, 0))
    {
        return true;
    }
    if (l == 3 && world->isBlockIndirectlyProvidingPowerTo(i, j, k - 1, 2))
    {
        return true;
    }
    if (l == 4 && world->isBlockIndirectlyProvidingPowerTo(i, j, k + 1, 3))
    {
        return true;
    }
    if (l == 1 && world->isBlockIndirectlyProvidingPowerTo(i - 1, j, k, 4))
    {
        return true;
    }
    return l == 2 && world->isBlockIndirectlyProvidingPowerTo(i + 1, j, k, 5);
}

void BlockRedstoneTorch::updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    bool flag = func_30002_h(world, i, j, k);
    for (; torchUpdates.size() > 0 && world->getWorldTime() - torchUpdates[0].updateTime > 100L; torchUpdates.erase(torchUpdates.begin()))
{
    }
    if (torchActive)
    {
        if (flag)
        {
            world->setBlockAndMetadataWithNotify(i, j, k, Block::torchRedstoneIdle->blockID, world->getBlockMetadata(i, j, k));
            if (checkForBurnout(world, i, j, k, true))
            {
                world->playSoundEffect((double)i + 0.5, (double)j + 0.5, (double)k + 0.5, "random.fizz", 0.5f, 2.6f + (world->rand->nextFloat() - world->rand->nextFloat()) * 0.8f);
                for (int l = 0; l < 5; l++)
                {
                    double d = (double)i + random.nextDouble() * 0.59999999999999998 + 0.20000000000000001;
                    double d1 = (double)j + random.nextDouble() * 0.59999999999999998 + 0.20000000000000001;
                    double d2 = (double)k + random.nextDouble() * 0.59999999999999998 + 0.20000000000000001;
                    world->spawnParticle("smoke", d, d1, d2, 0.0, 0.0, 0.0);
                }
            }
        }
    }
    else if (!flag && !checkForBurnout(world, i, j, k, false))
    {
        world->setBlockAndMetadataWithNotify(i, j, k, Block::torchRedstoneActive->blockID, world->getBlockMetadata(i, j, k));
    }
}

void BlockRedstoneTorch::onNeighborBlockChange(World* world, int i, int j, int k, int l)
{
    BlockTorch::onNeighborBlockChange(world, i, j, k, l);
    world->scheduleBlockUpdate(i, j, k, blockID, tickRate());
}

bool BlockRedstoneTorch::isIndirectlyPoweringTo(World* world, int i, int j, int k, int l)
{
    if (l == 0)
    {
        return isPoweringTo(world, i, j, k, l);
    }
    else
    {
        return false;
    }
}

int BlockRedstoneTorch::idDropped(int, RevisionEngine::util::Random&, int)
{
    return Block::torchRedstoneActive->blockID;
}

bool BlockRedstoneTorch::canProvidePower()
{
    return true;
}

void BlockRedstoneTorch::randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random)
{
    if (!torchActive)
    {
        return;
    }
    int l = world->getBlockMetadata(i, j, k);
    double d = (double)((float)i + 0.5f) + (double)(random.nextFloat() - 0.5f) * 0.20000000000000001;
    double d1 = (double)((float)j + 0.7f) + (double)(random.nextFloat() - 0.5f) * 0.20000000000000001;
    double d2 = (double)((float)k + 0.5f) + (double)(random.nextFloat() - 0.5f) * 0.20000000000000001;
    double d3 = 0.2199999988079071;
    double d4 = 0.27000001072883606;
    if (l == 1)
    {
        world->spawnParticle("reddust", d - d4, d1 + d3, d2, 0.0, 0.0, 0.0);
    }
    else if (l == 2)
    {
        world->spawnParticle("reddust", d + d4, d1 + d3, d2, 0.0, 0.0, 0.0);
    }
    else if (l == 3)
    {
        world->spawnParticle("reddust", d, d1 + d3, d2 - d4, 0.0, 0.0, 0.0);
    }
    else if (l == 4)
    {
        world->spawnParticle("reddust", d, d1 + d3, d2 + d4, 0.0, 0.0, 0.0);
    }
    else
    {
        world->spawnParticle("reddust", d, d1, d2, 0.0, 0.0, 0.0);
    }
}

} // namespace RevisionEngine
