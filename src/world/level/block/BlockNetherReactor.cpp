#include "world/level/block/BlockNetherReactor.h"

#include "world/level/block/NetherReactorPattern.h"
#include "locale/StatCollector.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/block/entity/TileEntityNetherReactor.h"
#include "world/level/World.h"
#include "world/level/dimension/WorldProvider.h"

#include <cmath>

namespace RevisionEngine
{

BlockNetherReactor::BlockNetherReactor(int i, int j) : BlockContainer(i, j, Material::iron)
{
    blockIndexInTexture = j;
}

bool BlockNetherReactor::blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (world->multiplayerWorld || entityplayer == nullptr || world->worldProvider == nullptr || world->worldProvider->worldType != 0)
    {
        return false;
    }
    NetherReactorPattern pattern;
    for (int level = 0; level <= 2; level++)
    {
        for (int x = -1; x <= 1; x++)
        {
            for (int z = -1; z <= 1; z++)
            {
                if (world->getBlockId(i + x, j + level - 1, k + z) != pattern.getBlockId(level, x + 1, z + 1))
                {
                    entityplayer->addChatMessage(StatCollector::translateToLocal("tile.netherreactor.notCorrectPattern"));
                    return false;
                }
            }
        }
    }

    if (!canSpawnStartNetherReactor(world, i, j, k, entityplayer))
    {
        return false;
    }

    entityplayer->addChatMessage(StatCollector::translateToLocal("tile.netherreactor.active"));
    TileEntityNetherReactor* reactor = dynamic_cast<TileEntityNetherReactor*>(world->getBlockTileEntity(i, j, k));
    if (reactor != nullptr)
    {
        reactor->lightItUp(i, j, k);
    }
    return true;
}

TileEntity* BlockNetherReactor::getBlockEntity()
{
    return new TileEntityNetherReactor();
}

int BlockNetherReactor::getBlockTextureFromSideAndMetadata(int, int j)
{
    switch (j)
    {
        case 1:
            return blockIndexInTexture - 1;
        case 2:
            return blockIndexInTexture - 2;
        default:
            return blockIndexInTexture;
    }
}

void BlockNetherReactor::setPhase(World* world, int i, int j, int k, int phase)
{
    if (world->getBlockMetadata(i, j, k) != phase)
    {
        world->setBlockMetadataWithNotify(i, j, k, phase);
    }
}

bool BlockNetherReactor::canSpawnStartNetherReactor(World* world, int i, int j, int k, EntityPlayer* entityplayer)
{
    if (!allPlayersCloseToReactor(world, i, j, k))
    {
        entityplayer->addChatMessage(StatCollector::translateToLocal("tile.netherreactor.allPlayersClose"));
        return false;
    }
    if (j > world->worldHeight - 28)
    {
        entityplayer->addChatMessage(StatCollector::translateToLocal("tile.netherreactor.tooLow"));
        return false;
    }
    if (j < 2)
    {
        entityplayer->addChatMessage(StatCollector::translateToLocal("tile.netherreactor.tooHigh"));
        return false;
    }
    return true;
}

bool BlockNetherReactor::allPlayersCloseToReactor(World* world, int i, int j, int k)
{
    for (EntityPlayer* player : world->playerEntities)
    {
        if (player == nullptr)
        {
            continue;
        }
        const double playerY = player->posY;
        if (std::abs(player->posX - static_cast<double>(i)) > 5.0 || std::abs(player->posZ - static_cast<double>(k)) > 5.0 || playerY < static_cast<double>(j) - 1.0 || playerY > static_cast<double>(j) + 1.0)
        {
            return false;
        }
    }
    return true;
}

} // namespace RevisionEngine
