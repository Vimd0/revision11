#include "world/level/block/entity/TileEntityNetherReactor.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFlower.h"
#include "world/level/block/BlockNetherReactor.h"
#include "world/level/block/NetherReactorPattern.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/monster/EntityPigZombie.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "nbt/NBTTagCompound.h"
#include "world/phys/AxisAlignedBB.h"
#include "world/phys/Vec3D.h"
#include "world/level/World.h"

#include <algorithm>
#include <cstdint>
#include <cmath>

namespace RevisionEngine
{

namespace
{
const int TICKS_PER_SECOND = 20;
const int REACTOR_DURATION_SECONDS = 46;
const int LEVEL_CHANGE_TIMES[] = {10, 13, 20, 22, 25, 30, 34, 36, 38, 40};
} // namespace

TileEntityNetherReactor::TileEntityNetherReactor() : isInitialized(false), hasFinished(false), progress(0), curLevel(0), finishedTicks(0)
{
}

void TileEntityNetherReactor::lightItUp(int x, int y, int z)
{
    curLevel = 0;
    BlockNetherReactor::setPhase(worldObj, x, y, z, 1);
    isInitialized = true;
    buildDome(x, y, z);
    worldObj->setNightMode(true);
}

void TileEntityNetherReactor::updateEntity()
{
    if (worldObj == nullptr || worldObj->multiplayerWorld)
    {
        return;
    }

    if (isInitialized && !hasFinished)
    {
        worldObj->setNightMode(true);
        progress++;
        if (progress % TICKS_PER_SECOND == 0)
        {
            const int currentTime = progress / TICKS_PER_SECOND;
            if (currentTime < 10)
            {
                tickGlowingRedstoneTransformation(currentTime);
            }
            if (currentTime > 42 && currentTime <= 45)
            {
                turnGlowingObsidianLayerToObsidian(45 - currentTime);
            }
            if (checkLevelChange(currentTime))
            {
                curLevel++;
                spawnItems(getNumItemsPerLevel(curLevel));
                trySpawnPigZombies(NUM_PIG_ZOMBIE_SLOTS, getNumEnemiesPerLevel(curLevel));
            }
        }
        if (progress > TICKS_PER_SECOND * REACTOR_DURATION_SECONDS)
        {
            finishReactorRun();
        }
    }
    else if (hasFinished)
    {
        finishedTicks++;
        if (finishedTicks % (TICKS_PER_SECOND * 60) == 0)
        {
            if (playersAreCloseBy())
            {
                trySpawnPigZombies(2, 3);
            }
            else
            {
                killPigZombies();
            }
        }
    }
}

void TileEntityNetherReactor::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    TileEntity::readFromNBT(nbttagcompound);
    isInitialized = nbttagcompound->getBoolean("IsInitialized");
    progress = nbttagcompound->getShort("Progress");
    hasFinished = nbttagcompound->getBoolean("HasFinished");
    finishedTicks = nbttagcompound->getInteger("FinishedTicks");
}

void TileEntityNetherReactor::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    TileEntity::writeToNBT(nbttagcompound);
    nbttagcompound->setString("id", "NetherReactor");
    nbttagcompound->setBoolean("IsInitialized", isInitialized);
    nbttagcompound->setShort("Progress", static_cast<std::int16_t>(progress));
    nbttagcompound->setBoolean("HasFinished", hasFinished);
    nbttagcompound->setInteger("FinishedTicks", finishedTicks);
}

int TileEntityNetherReactor::getNumEnemiesPerLevel(int level)
{
    if (level == 0)
    {
        return 3;
    }
    if (level < 4)
    {
        return 2;
    }
    if (level < 6)
    {
        return std::max(0, worldObj->rand->nextInt(2));
    }
    return std::max(0, worldObj->rand->nextInt(1));
}

int TileEntityNetherReactor::getNumItemsPerLevel(int level)
{
    if (level == 0)
    {
        return 3 * 3;
    }
    if (level < 4)
    {
        return 5 * 3;
    }
    if (level < 8)
    {
        return std::max(0, worldObj->rand->nextInt(14 * 3) - 4);
    }
    return std::max(0, worldObj->rand->nextInt(9 * 3) - 2);
}

void TileEntityNetherReactor::spawnItems(int count)
{
    for (int i = 0; i < count; i++)
    {
        spawnItem();
    }
}

RevisionEngine::util::Vec3D* TileEntityNetherReactor::getSpawnPosition(float minDistance, float variableDistance, float offset)
{
    const float distance = minDistance + worldObj->rand->nextFloat() * variableDistance;
    const float radians = worldObj->rand->nextFloat() * 3.1415927f * 2.0f;
    return RevisionEngine::util::Vec3D::createVector(std::sin(radians) * static_cast<double>(distance) + static_cast<double>(xCoord), static_cast<double>(offset) + static_cast<double>(yCoord), std::cos(radians) * static_cast<double>(distance) + static_cast<double>(zCoord));
}

void TileEntityNetherReactor::spawnEnemy()
{
    RevisionEngine::util::Vec3D* position = getSpawnPosition(3.0f, 4.0f, -1.0f);
    EntityPigZombie* zombie = new EntityPigZombie(worldObj);
    zombie->setLocationAndAngles(position->xCoord, position->yCoord, position->zCoord, 0.0f, 0.0f);
    worldObj->spawnEntityInWorld(zombie);
}

void TileEntityNetherReactor::spawnItem()
{
    RevisionEngine::util::Vec3D* position = getSpawnPosition(3.0f, 4.0f, -1.0f);
    EntityItem* item = new EntityItem(worldObj, position->xCoord, position->yCoord, position->zCoord, getSpawnItem());
    item->delayBeforeCanPickup = 10;
    item->age = 5400;
    worldObj->spawnEntityInWorld(item);
}

ItemStack* TileEntityNetherReactor::getSpawnItem()
{
    switch (worldObj->rand->nextInt(8))
    {
        case 0:
            return new ItemStack(Item::lightStoneDust, 3);
        case 1:
            return new ItemStack(Item::melonSeeds, 1);
        case 2:
            return new ItemStack(Block::mushroomBrown, 1);
        case 3:
            return new ItemStack(Block::mushroomRed, 1);
        case 4:
            return new ItemStack(Item::reed, 1);
        case 5:
            return new ItemStack(Block::cactus, 1);
        case 6:
            //return new ItemStack(Item::netherQuartz, 4);
            return getLowOddsSpawnItem();
        default:
            return getLowOddsSpawnItem();
    }
}

ItemStack* TileEntityNetherReactor::getLowOddsSpawnItem()
{
    if (worldObj->rand->nextInt(10) <= 9)
    {
        Item* items[] = {
            Item::arrow,
            Item::bed,
            Item::bone,
            Item::book,
            Item::bow,
            Item::bowlEmpty,
            Item::feather,
            Item::painting,
            Item::doorWood,
        };
        const int index = worldObj->rand->nextInt(static_cast<int>(sizeof(items) / sizeof(items[0])));
        return new ItemStack(items[index], 1);
    }

    return new ItemStack(Block::bookShelf, 1);
}

bool TileEntityNetherReactor::checkLevelChange(int currentTime)
{
    for (int levelChangeTime : LEVEL_CHANGE_TIMES)
    {
        if (levelChangeTime == currentTime)
        {
            return true;
        }
    }
    return false;
}

void TileEntityNetherReactor::clearDomeSpace(int x, int y, int z)
{
    for (int curX = -12; curX <= 12; curX++)
    {
        for (int curY = -3; curY < 40; curY++)
        {
            for (int curZ = -12; curZ <= 12; curZ++)
            {
                if (curY > 2 || curX < -1 || curX > 1 || curZ < -1 || curZ > 1)
                {
                    worldObj->setBlockWithNotify(curX + x, curY + y, curZ + z, 0);
                }
            }
        }
    }
}

void TileEntityNetherReactor::finishReactorRun()
{
    BlockNetherReactor::setPhase(worldObj, xCoord, yCoord, zCoord, 2);
    worldObj->setNightMode(false);
    hasFinished = true;
    finishedTicks = 0;
    deteriorateDome(xCoord, yCoord, zCoord);

    for (int curX = xCoord - 1; curX <= xCoord + 1; curX++)
    {
        for (int curY = yCoord - 1; curY <= yCoord + 1; curY++)
        {
            for (int curZ = zCoord - 1; curZ <= zCoord + 1; curZ++)
            {
                if (curX != xCoord || curY != yCoord || curZ != zCoord)
                {
                    worldObj->setBlockWithNotify(curX, curY, curZ, Block::obsidian->blockID);
                }
            }
        }
    }
}

int TileEntityNetherReactor::numOfFreeEnemySlots()
{
    int found = 0;
    RevisionEngine::util::AxisAlignedBB* area = RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(static_cast<double>(xCoord), static_cast<double>(yCoord), static_cast<double>(zCoord), static_cast<double>(xCoord + 1), static_cast<double>(yCoord + 1), static_cast<double>(zCoord + 1))->expand(7.0, 7.0, 7.0);
    std::vector<Entity*>& nearby = worldObj->getEntitiesWithinAABB<EntityPigZombie>(area);
    for (Entity* entity : nearby)
    {
        if (!entity->isDead && entity->isEntityAlive())
        {
            found++;
        }
    }
    return NUM_PIG_ZOMBIE_SLOTS - found;
}

void TileEntityNetherReactor::trySpawnPigZombies(int maxEnemies, int maxToSpawn)
{
    if (worldObj->difficultySetting == 0)
    {
        return;
    }

    int current = NUM_PIG_ZOMBIE_SLOTS - numOfFreeEnemySlots();
    for (int i = 0; i < maxToSpawn && current < maxEnemies; i++)
    {
        spawnEnemy();
        current++;
    }
}

void TileEntityNetherReactor::tickGlowingRedstoneTransformation(int currentTime)
{
    switch (currentTime)
    {
        case 2:
            turnLayerToGlowingObsidian(0, Block::cobblestone->blockID);
            break;
        case 3:
            turnLayerToGlowingObsidian(1, Block::cobblestone->blockID);
            break;
        case 4:
            turnLayerToGlowingObsidian(2, Block::cobblestone->blockID);
            break;
        case 7:
            turnLayerToGlowingObsidian(0, Block::blockGold->blockID);
            break;
        case 8:
            turnLayerToGlowingObsidian(1, Block::blockGold->blockID);
            break;
        case 9:
            turnLayerToGlowingObsidian(2, Block::blockGold->blockID);
            break;
        default:
            break;
    }
}

void TileEntityNetherReactor::turnLayerToGlowingObsidian(int layer, int blockId)
{
    NetherReactorPattern pattern;
    for (int checkX = -1; checkX <= 1; checkX++)
    {
        for (int checkZ = -1; checkZ <= 1; checkZ++)
        {
            if (pattern.getBlockId(layer, checkX + 1, checkZ + 1) == blockId)
            {
                worldObj->setBlockWithNotify(xCoord + checkX, yCoord - 1 + layer, zCoord + checkZ, Block::glowingObsidian->blockID);
            }
        }
    }
}

void TileEntityNetherReactor::turnGlowingObsidianLayerToObsidian(int layer)
{
    for (int checkX = -1; checkX <= 1; checkX++)
    {
        for (int checkZ = -1; checkZ <= 1; checkZ++)
        {
            if (worldObj->getBlockId(xCoord + checkX, yCoord - 1 + layer, zCoord + checkZ) != Block::netherReactor->blockID)
            {
                worldObj->setBlockWithNotify(xCoord + checkX, yCoord - 1 + layer, zCoord + checkZ, Block::obsidian->blockID);
            }
        }
    }
}

void TileEntityNetherReactor::buildDome(int x, int y, int z)
{
    buildFloorVolume(x, y - 3, z, 8, 2, Block::netherrack->blockID);
    buildHollowedVolume(x, y - 1, z, 8, 4, Block::netherrack->blockID, 0);
    buildFloorVolume(x, y - 1 + 4, z, 8, 1, Block::netherrack->blockID);
    buildCrookedRoofVolume(false, x, y - 1 + 5, z, 8, 1, Block::netherrack->blockID);
    buildCrookedRoofVolume(true, x, y - 1 + 6, z, 5, 8, Block::netherrack->blockID);
    buildCrookedRoofVolume(false, x, y - 1 + 12, z, 3, 14, Block::netherrack->blockID);
}

void TileEntityNetherReactor::buildHollowedVolume(int x, int y, int z, int expandWidth, int height, int wallBlockId, int clearBlockId)
{
    for (int curY = 0; curY < height; curY++)
    {
        for (int curX = -expandWidth; curX <= expandWidth; curX++)
        {
            for (int curZ = -expandWidth; curZ <= expandWidth; curZ++)
            {
                if (curX == -expandWidth || curX == expandWidth || curZ == -expandWidth || curZ == expandWidth)
                {
                    worldObj->setBlockWithNotify(curX + x, curY + y, curZ + z, wallBlockId);
                }
                else if (curY > 2 || curX < -1 || curX > 1 || curZ < -1 || curZ > 1)
                {
                    worldObj->setBlockWithNotify(curX + x, curY + y, curZ + z, clearBlockId);
                }
            }
        }
    }
}

void TileEntityNetherReactor::buildFloorVolume(int x, int y, int z, int expandWidth, int height, int blockId)
{
    for (int curY = 0; curY < height; curY++)
    {
        for (int curX = -expandWidth; curX <= expandWidth; curX++)
        {
            for (int curZ = -expandWidth; curZ <= expandWidth; curZ++)
            {
                worldObj->setBlockWithNotify(curX + x, curY + y, curZ + z, blockId);
            }
        }
    }
}

void TileEntityNetherReactor::buildCrookedRoofVolume(bool inverted, int x, int y, int z, int expandWidth, int height, int blockId)
{
    const int fullHeight = height + expandWidth;
    for (int curX = -expandWidth; curX <= expandWidth; curX++)
    {
        for (int curZ = -expandWidth; curZ <= expandWidth; curZ++)
        {
            const int offset = inverted ? ((-curX - curZ) / 2) : ((curX + curZ) / 2);
            const int acceptHeight = fullHeight + offset;
            for (int curY = 0; curY < fullHeight + expandWidth; curY++)
            {
                if (acceptHeight >= curY && (isEdge(curX, expandWidth, curZ) || acceptHeight == curY))
                {
                    worldObj->setBlockWithNotify(curX + x, curY + y, curZ + z, blockId);
                }
            }
        }
    }
}

bool TileEntityNetherReactor::isEdge(int x, int expandWidth, int z)
{
    return x == -expandWidth || x == expandWidth || z == -expandWidth || z == expandWidth;
}

void TileEntityNetherReactor::deteriorateDome(int x, int y, int z)
{
    deteriorateHollowedVolume(x, y - 1, z, 8, 5, 0);
    deteriorateCrookedRoofVolume(false, x, y - 1 + 5, z, 8, 1, 0);
    deteriorateCrookedRoofVolume(true, x, y - 1 + 6, z, 5, 8, 0);
    deteriorateCrookedRoofVolume(false, x, y - 1 + 12, z, 3, 14, 0);
}

void TileEntityNetherReactor::deteriorateCrookedRoofVolume(bool inverted, int x, int y, int z, int expandWidth, int height, int blockId)
{
    const int fullHeight = height + expandWidth;
    for (int curX = -expandWidth; curX <= expandWidth; curX++)
    {
        for (int curZ = -expandWidth; curZ <= expandWidth; curZ++)
        {
            const int offset = inverted ? ((-curX - curZ) / 2) : ((curX + curZ) / 2);
            const int acceptHeight = fullHeight + offset;
            for (int curY = 0; curY < fullHeight + expandWidth; curY++)
            {
                if (acceptHeight >= curY && isEdge(curX, expandWidth, curZ) && worldObj->rand->nextInt(4) == 0)
                {
                    worldObj->setBlockWithNotify(curX + x, curY + y, curZ + z, blockId);
                }
            }
        }
    }
}

void TileEntityNetherReactor::deteriorateHollowedVolume(int x, int y, int z, int expandWidth, int height, int blockId)
{
    for (int curY = 0; curY < height; curY++)
    {
        for (int curX = -expandWidth; curX <= expandWidth; curX++)
        {
            for (int curZ = -expandWidth; curZ <= expandWidth; curZ++)
            {
                if ((curX == -expandWidth || curX == expandWidth || curZ == -expandWidth || curZ == expandWidth)
                    && worldObj->rand->nextInt(3) == 0)
                {
                    worldObj->setBlockWithNotify(curX + x, curY + y, curZ + z, blockId);
                }
            }
        }
    }
}

bool TileEntityNetherReactor::playersAreCloseBy()
{
    for (EntityPlayer* player : worldObj->playerEntities)
    {
        if (player != nullptr && player->isEntityAlive()
            && player->getDistanceSq(static_cast<double>(xCoord) + 0.5, static_cast<double>(yCoord) + 0.5, static_cast<double>(zCoord) + 0.5) < 1600.0)
        {
            return true;
        }
    }
    return false;
}

void TileEntityNetherReactor::killPigZombies()
{
    RevisionEngine::util::AxisAlignedBB* area = RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(static_cast<double>(xCoord), static_cast<double>(yCoord), static_cast<double>(zCoord), static_cast<double>(xCoord + 1), static_cast<double>(yCoord + 1), static_cast<double>(zCoord + 1))->expand(40.0, 40.0, 40.0);
    std::vector<Entity*>& nearby = worldObj->getEntitiesWithinAABB<EntityPigZombie>(area);
    for (Entity* entity : nearby)
    {
        entity->setEntityDead();
    }
}

} // namespace RevisionEngine
