#include "world/level/SpawnerAnimals.h"

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/entity/Entity.h"
#include "world/entity/animal/EntityAnimal.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/EntityList.h"
#include "world/entity/EntityMob.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/animal/EntitySheep.h"
#include "world/entity/monster/EntitySkeleton.h"
#include "world/entity/monster/EntitySpider.h"
#include "world/entity/EntityWaterMob.h"
#include "world/entity/EnumCreatureType.h"
#include "world/entity/IMob.h"
#include "world/level/block/BlockBed.h"
#include "world/level/material/Material.h"
#include "world/level/pathfinder/PathEntity.h"
#include "world/level/pathfinder/PathPoint.h"
#include "world/level/chunk/ChunkCoordinates.h"
#include "world/entity/SpawnListEntry.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "world/level/WorldChunkManager.h"
#include "util/weighted/WeightedRandom.h"
#include "util/weighted/WeightedRandomChoice.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <unordered_map>
#include <vector>

namespace RevisionEngine
{

namespace
{

struct ChunkCoordHash
{
    std::size_t operator()(const ChunkCoordIntPair& c) const
    {
        return static_cast<std::size_t>(c.hashCode());
    }
};

ChunkPosition getRandomSpawningPointInChunk(World* world, int chunkXBase, int chunkZBase)
{
    int x = chunkXBase + world->rand->nextInt(16);
    int y = world->rand->nextInt(world->worldHeight);
    int z = chunkZBase + world->rand->nextInt(16);
    return ChunkPosition(x, y, z);
}

bool canCreatureTypeSpawnAtLocation(EnumCreatureType* type, World* world, int x, int y, int z)
{
    // Console finite maps do not simulate the void beyond their border:
    // nothing may be placed there either by the spawner or by the world generation.
    if (!world->isWithinWorldBounds(x, z))
    {
        return false;
    }
    if (type->getCreatureMaterial() == Material::water)
    {
        return world->getBlockMaterial(x, y, z)->getIsLiquid() && !world->isBlockNormalCube(x, y + 1, z);
    }
    return world->isBlockNormalCube(x, y - 1, z)
        && !world->isBlockNormalCube(x, y, z)
        && !world->getBlockMaterial(x, y, z)->getIsLiquid()
        && !world->isBlockNormalCube(x, y + 1, z);
}

void creatureSpecificInit(EntityLiving* entity, World* world, float fx, float fy, float fz)
{
    static util::Random pocketBabyRandom(98495119LL);
    if (dynamic_cast<EntitySpider*>(entity) != nullptr && world->rand->nextInt(100) == 0)
    {
        EntitySkeleton* skeleton = new EntitySkeleton(world);
        skeleton->setLocationAndAngles(fx, fy, fz, entity->rotationYaw, 0.0f);
        world->spawnEntityInWorld(skeleton);
        skeleton->mountEntity(entity);
    }
    else if (dynamic_cast<EntitySheep*>(entity) != nullptr)
    {
        static_cast<EntitySheep*>(entity)->setFleeceColor(EntitySheep::getRandomFleeceColor(world->rand));
    }
    EntityAnimal* animal = dynamic_cast<EntityAnimal*>(entity);
    if (PocketContent::isPocketWorld(world) && animal != nullptr && pocketBabyRandom.nextFloat() < 0.5f)
    {
        // Pocket's gives naturally spawned animals a
        // deterministic one-in-two chance to be babies.
        animal->setDelay(-24000);
    }
}

std::vector<WeightedRandomChoice*> toWeightedChoices(const std::vector<SpawnListEntry*>& entries)
{
    std::vector<WeightedRandomChoice*> choices;
    choices.reserve(entries.size());
    for (SpawnListEntry* entry : entries)
    {
        choices.push_back(entry);
    }
    return choices;
}

std::string entryClassName(const SpawnListEntry* entry)
{
    return entry->entityClass != nullptr ? static_cast<const char*>(entry->entityClass) : std::string();
}

SpawnListEntry* chooseSpawnEntry(World* world, std::vector<SpawnListEntry*>& entries)
{
    if (entries.empty())
    {
        return nullptr;
    }
    if (PocketContent::isPocketWorld(world))
    {
        std::vector<SpawnListEntry*> filtered;
        filtered.reserve(entries.size());
        for (SpawnListEntry* entry : entries)
        {
            if (entry != nullptr && PocketContent::isAllowedEntityName(entryClassName(entry)))
            {
                filtered.push_back(entry);
            }
        }
        if (filtered.empty())
        {
            return nullptr;
        }
        std::vector<WeightedRandomChoice*> choices = toWeightedChoices(filtered);
        return static_cast<SpawnListEntry*>(WeightedRandom::func_35733_a(*world->rand, choices));
    }
    std::vector<WeightedRandomChoice*> choices = toWeightedChoices(entries);
    return static_cast<SpawnListEntry*>(WeightedRandom::func_35733_a(*world->rand, choices));
}

int countEntitiesOfType(World* world, const std::string& name)
{
    int count = 0;
    for (Entity* entity : world->loadedEntityList)
    {
        if (EntityList::func_44040_a(EntityList::getEntityID(entity)) == name)
        {
            count++;
        }
    }
    return count;
}

EntityLiving* spawnEntryAt(World* world, SpawnListEntry* entry, int x, int y, int z)
{
    if (entry == nullptr || !world->isWithinWorldBounds(x, z))
    {
        return nullptr;
    }
    Entity* entity = EntityList::createEntityInWorld(entryClassName(entry), world);
    if (entity == nullptr)
    {
        return nullptr;
    }
    entity->setLocationAndAngles(static_cast<double>(x) + 0.5, static_cast<double>(y), static_cast<double>(z) + 0.5, world->rand->nextFloat() * 360.0f, 0.0f);
    EntityLiving* living = dynamic_cast<EntityLiving*>(entity);
    if (living == nullptr || !living->getCanSpawnHere())
    {
        delete entity;
        return nullptr;
    }
    world->spawnEntityInWorld(entity);
    creatureSpecificInit(living, world, static_cast<float>(x) + 0.5f, static_cast<float>(y), static_cast<float>(z) + 0.5f);
    return living;
}

std::unordered_map<World*, int> pocketSpawnTicks;
std::unordered_map<World*, unsigned int> pocketPlayerCursors;

} // namespace

std::string SpawnerAnimals::entityClassToString(const void* entityClass)
{
    return static_cast<const char*>(entityClass);
}

int SpawnerAnimals::countEntities(World* world, EnumCreatureType* type)
{
    int count = 0;
    std::vector<Entity*>& entities = world->loadedEntityList;
    for (size_t i = 0; i < entities.size(); i++)
    {
        Entity* e = entities[i];
        if (type == EnumCreatureType::monster)
        {
            if (dynamic_cast<IMob*>(e) != nullptr)
            {
                count++;
            }
        }
        else if (type == EnumCreatureType::creature)
        {
            if (dynamic_cast<EntityAnimal*>(e) != nullptr)
            {
                count++;
            }
        }
        else if (type == EnumCreatureType::waterCreature)
        {
            if (dynamic_cast<EntityWaterMob*>(e) != nullptr)
            {
                count++;
            }
        }
    }
    return count;
}

Entity* SpawnerAnimals::spawnCreature(World* world, const std::string& entityName, int x, int y, int z)
{
    // Finite maps never spawn anything in the continuation terrain beyond their border.
    if (!world->isWithinWorldBounds(x, z))
    {
        return nullptr;
    }
    Entity* entity = EntityList::createEntityInWorld(entityName, world);
    if (entity == nullptr)
    {
        return nullptr;
    }
    entity->setLocationAndAngles(static_cast<double>(x) + 0.5, static_cast<double>(y), static_cast<double>(z) + 0.5, 0.0f, 0.0f);
    EntityLiving* living = dynamic_cast<EntityLiving*>(entity);
    if (living != nullptr)
    {
        if (living->getCanSpawnHere())
        {
            world->spawnEntityInWorld(entity);
        }
        else
        {
            delete entity;
            return nullptr;
        }
    }
    return entity;
}

void SpawnerAnimals::onWorldUnloaded(World* world)
{
    pocketSpawnTicks.erase(world);
    pocketPlayerCursors.erase(world);
}

int SpawnerAnimals::performSpawning(World* world, bool spawnHostileMobs, bool spawnPeacefulMobs)
{
    if (!spawnHostileMobs && !spawnPeacefulMobs)
    {
        return 0;
    }

    std::unordered_map<ChunkCoordIntPair, bool, ChunkCoordHash> eligibleChunksForSpawning;
    eligibleChunksForSpawning.clear();

    for (size_t pi = 0; pi < world->playerEntities.size(); pi++)
    {
        EntityPlayer* player = world->playerEntities[pi];
        int playerChunkX = util::MathHelper::floor_double(player->posX / 16.0);
        int playerChunkZ = util::MathHelper::floor_double(player->posZ / 16.0);
        for (int dx = -8; dx <= 8; dx++)
        {
            for (int dz = -8; dz <= 8; dz++)
            {
                bool border = dx == -8 || dx == 8 || dz == -8 || dz == 8;
                ChunkCoordIntPair c(dx + playerChunkX, dz + playerChunkZ);
                if (!world->isWithinWorldChunkBounds(c.chunkXPos, c.chunkZPos))
                {
                    // Finite worlds never spawn outside their border.
                    continue;
                }
                if (!border)
                {
                    eligibleChunksForSpawning[c] = false;
                }
                else if (eligibleChunksForSpawning.find(c) == eligibleChunksForSpawning.end())
                {
                    eligibleChunksForSpawning[c] = true;
                }
            }
        }
    }

    int totalSpawned = 0;
    ChunkCoordinates spawnPoint = world->getSpawnPoint();

    EnumCreatureType* types[3] = { EnumCreatureType::monster, EnumCreatureType::creature, EnumCreatureType::waterCreature };

    for (int t = 0; t < 3; t++)
    {
        EnumCreatureType* type = types[t];
        bool peaceful = type->getPeacefulCreature();
        if ((!peaceful || spawnPeacefulMobs) && (peaceful || spawnHostileMobs) && countEntities(world, type) <= type->getMaxNumberOfCreature() * static_cast<int>(eligibleChunksForSpawning.size()) / 256)
        {
            for (auto& entry : eligibleChunksForSpawning)
            {
                if (entry.second)
                {
                    continue; // border chunks (value true) are only used to size the count gate.
                }
                ChunkCoordIntPair chunk = entry.first;
                ChunkPosition randPoint = getRandomSpawningPointInChunk(world, chunk.chunkXPos * 16, chunk.chunkZPos * 16);
                int x = randPoint.x;
                int y = randPoint.y;
                int z = randPoint.z;
                if (!world->isWithinWorldBounds(x, z))
                {
                    continue;
                }
                if (!world->isBlockNormalCube(x, y, z) && world->getBlockMaterial(x, y, z) == type->getCreatureMaterial())
                {
                    int innerCount = 0;
                    for (int round = 0; round < 3; round++)
                    {
                        int cx = x;
                        int cy = y;
                        int cz = z;
                        SpawnListEntry* entry2 = nullptr;
                        bool done = false;
                        for (int attempt = 0; attempt < 4 && !done; attempt++)
                        {
                            cx += world->rand->nextInt(6) - world->rand->nextInt(6);
                            cy += world->rand->nextInt(1) - world->rand->nextInt(1);
                            cz += world->rand->nextInt(6) - world->rand->nextInt(6);
                            if (canCreatureTypeSpawnAtLocation(type, world, cx, cy, cz))
                            {
                                float fx = static_cast<float>(cx) + 0.5f;
                                float fy = static_cast<float>(cy);
                                float fz = static_cast<float>(cz) + 0.5f;
                                if (world->getClosestPlayer(fx, fy, fz, 24.0) == nullptr)
                                {
                                    float sx = fx - static_cast<float>(spawnPoint.posX);
                                    float sy = fy - static_cast<float>(spawnPoint.posY);
                                    float sz = fz - static_cast<float>(spawnPoint.posZ);
                                    if (sx * sx + sy * sy + sz * sz >= 576.0f)
                                    {
                                        if (entry2 == nullptr)
                                        {
                                            entry2 = world->func_40474_a(type, cx, cy, cz);
                                            if (entry2 == nullptr)
                                            {
                                                continue; // Java: break label101 -> next attempt
                                            }
                                        }
                                        Entity* entity = EntityList::createEntityInWorld(entityClassToString(entry2->entityClass), world);
                                        if (entity == nullptr)
                                        {
                                            continue;
                                        }
                                        entity->setLocationAndAngles(fx, fy, fz, world->rand->nextFloat() * 360.0f, 0.0f);
                                        EntityLiving* living = dynamic_cast<EntityLiving*>(entity);
                                        if (living != nullptr && living->getCanSpawnHere())
                                        {
                                            innerCount++;
                                            world->spawnEntityInWorld(entity);
                                            creatureSpecificInit(living, world, fx, fy, fz);
                                            if (innerCount >= living->getMaxSpawnedInChunk())
                                            {
                                                done = true; // Java: continue label108 -> next chunk
                                                break;
                                            }
                                        }
                                        totalSpawned += innerCount; // Java: repeat accumulation quirk preserved
                                    }
                                }
                            }
                        }
                        if (done)
                        {
                            break;
                        }
                    }
                }
            }
        }
    }
    return totalSpawned;
}

int SpawnerAnimals::performBetaSpawning(World* world, bool spawnHostileMobs, bool spawnPeacefulMobs)
{
    if (!spawnHostileMobs && !spawnPeacefulMobs)
    {
        return 0;
    }

    // b1.7.3 used the full 17x17 chunk square (including its border) for the
    // population gate and spawning. The 1.1 spawner excludes that border and
    // then picks a biome from the spawn point; that is the main reason the two worlds behaved differently.
    std::unordered_map<ChunkCoordIntPair, bool, ChunkCoordHash> eligibleChunks;
    for (EntityPlayer* player : world->playerEntities)
    {
        int playerChunkX = util::MathHelper::floor_double(player->posX / 16.0);
        int playerChunkZ = util::MathHelper::floor_double(player->posZ / 16.0);
        for (int dx = -8; dx <= 8; dx++)
        {
            for (int dz = -8; dz <= 8; dz++)
            {
                int chunkX = playerChunkX + dx;
                int chunkZ = playerChunkZ + dz;
                if (!world->isWithinWorldChunkBounds(chunkX, chunkZ))
                {
                    continue;
                }
                eligibleChunks[ChunkCoordIntPair(chunkX, chunkZ)] = false;
            }
        }
    }

    int totalSpawned = 0;
    ChunkCoordinates spawnPoint = world->getSpawnPoint();
    EnumCreatureType* types[3] = { EnumCreatureType::monster, EnumCreatureType::creature, EnumCreatureType::waterCreature };
    WorldChunkManager* manager = world->getWorldChunkManager();

    for (EnumCreatureType* type : types)
    {
        bool peaceful = type->getPeacefulCreature();
        if ((!peaceful && !spawnHostileMobs) || (peaceful && !spawnPeacefulMobs))
        {
            continue;
        }
        if (countEntities(world, type) > type->getMaxNumberOfCreature() * static_cast<int>(eligibleChunks.size()) / 256)
        {
            continue;
        }

        for (auto& chunkEntry : eligibleChunks)
        {
            ChunkCoordIntPair chunk = chunkEntry.first;
            BiomeGenBase* biome = manager != nullptr ? manager->getBiomeGenAtChunkCoord(&chunk) : nullptr;
            if (biome == nullptr)
            {
                continue;
            }
            std::vector<SpawnListEntry*>& entries = biome->getSpawnableList(type);
            SpawnListEntry* chosen = chooseSpawnEntry(world, entries);
            if (chosen == nullptr)
            {
                continue;
            }

            ChunkPosition point = getRandomSpawningPointInChunk(world, chunk.chunkXPos * 16, chunk.chunkZPos * 16);
            int startX = point.x;
            int startY = point.y;
            int startZ = point.z;
            if (world->isBlockNormalCube(startX, startY, startZ) ||
                world->getBlockMaterial(startX, startY, startZ) != type->getCreatureMaterial())
            {
                continue;
            }

            int spawnedInChunk = 0;
            bool leaveChunk = false;
            for (int round = 0; round < 3 && !leaveChunk; round++)
            {
                int x = startX;
                int y = startY;
                int z = startZ;
                for (int attempt = 0; attempt < 4; attempt++)
                {
                    x += world->rand->nextInt(6) - world->rand->nextInt(6);
                    y += world->rand->nextInt(1) - world->rand->nextInt(1);
                    z += world->rand->nextInt(6) - world->rand->nextInt(6);
                    if (!canCreatureTypeSpawnAtLocation(type, world, x, y, z))
                    {
                        continue;
                    }
                    float fx = static_cast<float>(x) + 0.5f;
                    float fy = static_cast<float>(y);
                    float fz = static_cast<float>(z) + 0.5f;
                    if (world->getClosestPlayer(fx, fy, fz, 24.0) != nullptr)
                    {
                        continue;
                    }
                    float sx = fx - static_cast<float>(spawnPoint.posX);
                    float sy = fy - static_cast<float>(spawnPoint.posY);
                    float sz = fz - static_cast<float>(spawnPoint.posZ);
                    if (sx * sx + sy * sy + sz * sz < 576.0f)
                    {
                        continue;
                    }
                    EntityLiving* living = spawnEntryAt(world, chosen, x, y, z);
                    if (living == nullptr)
                    {
                        continue;
                    }
                    spawnedInChunk++;
                    totalSpawned++;
                    if (spawnedInChunk >= living->getMaxSpawnedInChunk())
                    {
                        leaveChunk = true;
                        break;
                    }
                }
            }
        }
    }
    return totalSpawned;
}

bool SpawnerAnimals::attackSleepingPlayers(World* world)
{
    if (world == nullptr || !BetaContent::isBetaWorld(world))
    {
        return false;
    }

    // Beta nightmare mobs chooses one of these.
    static const char* const bedEnemies[] = {"Spider", "Zombie", "Skeleton"};
    bool somebodyWokeUp = false;

    for (EntityPlayer* player : world->playerEntities)
    {
        if (player == nullptr || !player->isPlayerSleeping() || player->bedChunkCoordinates == nullptr)
        {
            continue;
        }

        bool nextPlayer = false;
        for (int attempt = 0; attempt < 20 && !nextPlayer; attempt++)
        {
            int x = util::MathHelper::floor_double(player->posX) + world->rand->nextInt(32) - world->rand->nextInt(32);
            int z = util::MathHelper::floor_double(player->posZ) + world->rand->nextInt(32) - world->rand->nextInt(32);
            int yStart = util::MathHelper::floor_double(player->posY) + world->rand->nextInt(16) - world->rand->nextInt(16);
            if (yStart < 1)
            {
                yStart = 1;
            }
            else if (yStart > world->worldHeight - 1)
            {
                yStart = world->worldHeight - 1;
            }

            const char* enemyName = bedEnemies[world->rand->nextInt(static_cast<int>(sizeof(bedEnemies) / sizeof(bedEnemies[0])))];
            int y = yStart;
            while (y > 2 && !world->isBlockNormalCube(x, y - 1, z))
            {
                y--;
            }
            while (y < yStart + 16 && y < world->worldHeight &&
                   !canCreatureTypeSpawnAtLocation(EnumCreatureType::monster, world, x, y, z))
            {
                y++;
            }
            if (y >= yStart + 16 || y >= world->worldHeight)
            {
                continue;
            }

            Entity* entity = EntityList::createEntityInWorld(enemyName, world);
            EntityLiving* mob = dynamic_cast<EntityLiving*>(entity);
            if (mob == nullptr)
            {
                delete entity;
                continue;
            }
            mob->setLocationAndAngles(static_cast<double>(x) + 0.5, static_cast<double>(y), static_cast<double>(z) + 0.5, world->rand->nextFloat() * 360.0f, 0.0f);
            if (!mob->getCanSpawnHere())
            {
                delete mob;
                continue;
            }

            ChunkCoordinates* bedPos = BlockBed::getNearestEmptyChunkCoordinates(world, player->bedChunkCoordinates->posX, player->bedChunkCoordinates->posY, player->bedChunkCoordinates->posZ, 1);
            if (bedPos == nullptr)
            {
                bedPos = new ChunkCoordinates(x, y + 1, z);
            }

            PathEntity* path = world->getEntityPathToXYZ(mob, bedPos->posX, bedPos->posY, bedPos->posZ, 32.0f);
            bool reachedBed = false;
            if (path != nullptr && path->pathLength > 1)
            {
                PathPoint* last = path->getFinalPathPoint();
                reachedBed = last != nullptr && std::abs(last->xCoord - bedPos->posX) < 1.5 && std::abs(last->zCoord - bedPos->posZ) < 1.5 && std::abs(last->yCoord - bedPos->posY) < 1.5;
            }

            if (reachedBed)
            {
                mob->setLocationAndAngles(static_cast<double>(bedPos->posX) + 0.5, static_cast<double>(bedPos->posY), static_cast<double>(bedPos->posZ) + 0.5, 0.0f, 0.0f);
                if (world->spawnEntityInWorld(mob))
                {
                    creatureSpecificInit(mob, world, static_cast<float>(bedPos->posX) + 0.5f, static_cast<float>(bedPos->posY), static_cast<float>(bedPos->posZ) + 0.5f);
                    mob->finalizeMobSpawn();
                    player->wakeUpPlayer(true, false, false);
                    mob->playLivingSound();
                    somebodyWokeUp = true;
                    nextPlayer = true;
                }
                else
                {
                    delete mob;
                }
            }
            else
            {
                delete mob;
            }
            delete bedPos;
        }
    }

    return somebodyWokeUp;
}

int SpawnerAnimals::performBetaEndGiantSpawning(World* world, bool spawnHostileMobs)
{
    if (!spawnHostileMobs || world == nullptr || world->playerEntities.empty())
    {
        return 0;
    }
    // The encounter is one-shot: a killed Giant is recorded in the world's
    // saved data, so leaving and re-entering the dimension does not bring it back.
    if (world->getWorldInfo() != nullptr && world->getWorldInfo()->isGiantDefeated())
    {
        return 0;
    }
    // One Giant at a time is enough: it never burns away in daylight, so a
    // second one would only crowd an already rare encounter off the islands.
    if (countEntitiesOfType(world, "Giant") >= 1)
    {
        return 0;
    }
    // 1-in-60 roll per spawn pass while no Giant is already alive.
    if (world->rand->nextInt(60) != 0)
    {
        return 0;
    }

    EntityPlayer* player = world->playerEntities[world->rand->nextInt(static_cast<int>(world->playerEntities.size()))];
    const float angle = world->rand->nextFloat() * 3.1415927f * 2.0f;
    const int distance = 24 + world->rand->nextInt(25);
    const int x = util::MathHelper::floor_double(player->posX + std::cos(angle) * distance);
    const int z = util::MathHelper::floor_double(player->posZ + std::sin(angle) * distance);
    if (!world->isWithinWorldBounds(x, z))
    {
        return 0;
    }
    // Put it on the island terrain around the player. The top solid block is
    // the surface of a sky island; open void yields no candidate at all.
    const int y = world->getTopSolidOrLiquidBlock(x, z);
    if (y <= 0 || y >= world->worldHeight)
    {
        return 0;
    }
    if (!world->isBlockNormalCube(x, y - 1, z) || world->isBlockNormalCube(x, y, z) ||
        world->getBlockMaterial(x, y, z)->getIsLiquid())
    {
        return 0;
    }
    // Giants refuse low light. Level 8 is reached as the sun comes up, so a
    // bright dawn qualifies while night, caves and heavy shade do not.
    if (world->getBlockLightValue(x, y, z) < 8)
    {
        return 0;
    }
    if (world->getClosestPlayer(static_cast<double>(x) + 0.5, static_cast<double>(y), static_cast<double>(z) + 0.5, 24.0) != nullptr)
    {
        return 0;
    }

    Entity* entity = EntityList::createEntityInWorld("Giant", world);
    if (entity == nullptr)
    {
        return 0;
    }
    entity->setLocationAndAngles(static_cast<double>(x) + 0.5, static_cast<double>(y), static_cast<double>(z) + 0.5, world->rand->nextFloat() * 360.0f, 0.0f);
    EntityLiving* living = dynamic_cast<EntityLiving*>(entity);
    if (living == nullptr || !living->getCanSpawnHere())
    {
        delete entity;
        return 0;
    }
    world->spawnEntityInWorld(entity);
    return 1;
}

int SpawnerAnimals::performPocketSpawning(World* world, bool spawnHostileMobs, bool spawnPeacefulMobs)
{
    if (!spawnHostileMobs && !spawnPeacefulMobs)
    {
        return 0;
    }

    int& tickCounter = pocketSpawnTicks[world];
    if (++tickCounter < 2)
    {
        return 0;
    }
    tickCounter = 0;

    // Pocket disables enemy spawning entirely on a friendly-spawn pass.
    if (spawnPeacefulMobs)
    {
        spawnHostileMobs = false;
    }

    std::vector<ChunkCoordIntPair> chunksToPoll;
    if (spawnPeacefulMobs && world->isFiniteWorld())
    {
        for (int chunkX = world->getWorldMinChunk(); chunkX < world->getWorldMaxChunk(); chunkX++)
        {
            for (int chunkZ = world->getWorldMinChunk(); chunkZ < world->getWorldMaxChunk(); chunkZ++)
            {
                chunksToPoll.push_back(ChunkCoordIntPair(chunkX, chunkZ));
            }
        }
    }
    else if (!world->playerEntities.empty())
    {
        unsigned int& cursor = pocketPlayerCursors[world];
        if (cursor >= world->playerEntities.size())
        {
            cursor = 0;
        }
        EntityPlayer* player = world->playerEntities[cursor];
        cursor = (cursor + 1) % static_cast<unsigned int>(world->playerEntities.size());
        int playerChunkX = util::MathHelper::floor_double(player->posX / 16.0);
        int playerChunkZ = util::MathHelper::floor_double(player->posZ / 16.0);
        for (int dx = -8; dx <= 8; dx++)
        {
            for (int dz = -8; dz <= 8; dz++)
            {
                int chunkX = playerChunkX + dx;
                int chunkZ = playerChunkZ + dz;
                if (world->isWithinWorldChunkBounds(chunkX, chunkZ))
                {
                    chunksToPoll.push_back(ChunkCoordIntPair(chunkX, chunkZ));
                }
            }
        }
    }
    const int chunkCount = static_cast<int>(chunksToPoll.size());
    const int chunkStart = chunkCount > 0 ? world->rand->nextInt(chunkCount) : 0;

    int totalSpawned = 0;
    ChunkCoordinates spawnPoint = world->getSpawnPoint();
    WorldChunkManager* manager = world->getWorldChunkManager();
    EnumCreatureType* types[3] = { EnumCreatureType::monster, EnumCreatureType::creature, EnumCreatureType::waterCreature };

    std::unordered_map<std::string, int> entityCounts;
    for (Entity* entity : world->loadedEntityList)
    {
        if (entity != nullptr)
        {
            entityCounts[EntityList::func_44040_a(EntityList::getEntityID(entity))]++;
        }
    }

    for (EnumCreatureType* type : types)
    {
        bool peaceful = type->getPeacefulCreature();
        if ((peaceful && !spawnPeacefulMobs) || (!peaceful && !spawnHostileMobs))
        {
            continue;
        }
        // Pocket's level caps, not the 1.1 per-256-chunk caps. Twenty monsters
        // is high for a map with no caves: the surface itself is the spawn
        // floor, and the two-tick cadence keeps it populated at night.
        const int categoryCap = type == EnumCreatureType::monster ? 20 : type == EnumCreatureType::creature ? 15 : 10;
        if (countEntities(world, type) > categoryCap)
        {
            continue;
        }

        for (int chunkIndex = 0; chunkIndex < chunkCount; chunkIndex++)
        {
            ChunkCoordIntPair chunk = chunksToPoll[(chunkStart + chunkIndex) % chunkCount];
            ChunkPosition point = getRandomSpawningPointInChunk(world, chunk.chunkXPos * 16, chunk.chunkZPos * 16);
            int startX = point.x;
            int startY = point.y;
            int startZ = point.z;
            if (world->isBlockNormalCube(startX, startY, startZ) ||
                world->getBlockMaterial(startX, startY, startZ) != type->getCreatureMaterial())
            {
                continue;
            }
            BiomeGenBase* biome = manager != nullptr ? manager->getBiomeGenAtChunkCoord(&chunk) : nullptr;
            if (biome == nullptr)
            {
                continue;
            }
            SpawnListEntry* chosen = chooseSpawnEntry(world, biome->getSpawnableList(type));
            if (chosen == nullptr)
            {
                continue;
            }

            int maxOfType = 999;
            int countOfType = 0;
            if (type == EnumCreatureType::monster)
            {
                maxOfType = (3 * chosen->itemWeight * categoryCap) / (2 * 30);
                countOfType = entityCounts[entryClassName(chosen)];
                if (countOfType >= maxOfType)
                {
                    continue;
                }
            }
            int groupSize = chosen->field_35591_b + world->rand->nextInt(1 + chosen->field_35592_c - chosen->field_35591_b);
            int clusterSize = 0;

            for (int round = 0; round < 3 && clusterSize < groupSize; round++)
            {
                int x = startX;
                int y = startY;
                int z = startZ;
                for (int attempt = 0; attempt < 4 && clusterSize < groupSize; attempt++)
                {
                    x += world->rand->nextInt(6) - world->rand->nextInt(6);
                    y += world->rand->nextInt(1) - world->rand->nextInt(1);
                    z += world->rand->nextInt(6) - world->rand->nextInt(6);
                    if (!canCreatureTypeSpawnAtLocation(type, world, x, y, z))
                    {
                        continue;
                    }
                    float fx = static_cast<float>(x) + 0.5f;
                    float fy = static_cast<float>(y);
                    float fz = static_cast<float>(z) + 0.5f;
                    if (world->getClosestPlayer(fx, fy, fz, 24.0) != nullptr)
                    {
                        continue;
                    }
                    float sx = fx - static_cast<float>(spawnPoint.posX);
                    float sy = fy - static_cast<float>(spawnPoint.posY);
                    float sz = fz - static_cast<float>(spawnPoint.posZ);
                    if (sx * sx + sy * sy + sz * sz < 576.0f)
                    {
                        continue;
                    }
                    if (type == EnumCreatureType::monster && countOfType >= maxOfType)
                    {
                        break;
                    }
                    EntityLiving* living = spawnEntryAt(world, chosen, x, y, z);
                    if (living == nullptr)
                    {
                        continue;
                    }
                    clusterSize++;
                    totalSpawned++;
                    if (type == EnumCreatureType::monster)
                    {
                        countOfType++;
                        entityCounts[entryClassName(chosen)]++;
                    }
                    if (clusterSize >= living->getMaxSpawnedInChunk())
                    {
                        clusterSize = groupSize;
                        break;
                    }
                }
            }
        }
    }
    return totalSpawned;
}

void SpawnerAnimals::func_35957_a(World* world, BiomeGenBase* biome, int chunkX, int chunkZ, int sizeX, int sizeZ, util::Random& random)
{
    if (biome == nullptr)
    {
        return;
    }
    std::vector<SpawnListEntry*>& creatureEntries = biome->getSpawnableList(EnumCreatureType::creature);
    if (creatureEntries.empty())
    {
        return;
    }
    std::vector<WeightedRandomChoice*> choices = toWeightedChoices(creatureEntries);

    while (random.nextFloat() < biome->getSpawningChance())
    {
        SpawnListEntry* entry = static_cast<SpawnListEntry*>(WeightedRandom::func_35733_a(*world->rand, choices));
        if (entry == nullptr)
        {
            continue;
        }
        int groupSize = entry->field_35591_b + random.nextInt(1 + entry->field_35592_c - entry->field_35591_b);
        int j1 = chunkX + random.nextInt(sizeX);
        int k1 = chunkZ + random.nextInt(sizeZ);
        int l1 = j1;
        int i2 = k1;
        for (int n = 0; n < groupSize; n++)
        {
            bool spawned = false;
            for (int attempt = 0; !spawned && attempt < 4; attempt++)
            {
                int l2 = world->getTopSolidOrLiquidBlock(j1, k1);
                if (canCreatureTypeSpawnAtLocation(EnumCreatureType::creature, world, j1, l2, k1))
                {
                    float fx = static_cast<float>(j1) + 0.5f;
                    float fy = static_cast<float>(l2);
                    float fz = static_cast<float>(k1) + 0.5f;
                    Entity* entity = EntityList::createEntityInWorld(entityClassToString(entry->entityClass), world);
                    if (entity != nullptr)
                    {
                        entity->setLocationAndAngles(fx, fy, fz, random.nextFloat() * 360.0f, 0.0f);
                        world->spawnEntityInWorld(entity);
                        EntityLiving* living = dynamic_cast<EntityLiving*>(entity);
                        if (living != nullptr)
                        {
                            creatureSpecificInit(living, world, fx, fy, fz);
                        }
                        spawned = true;
                    }
                }
                j1 += random.nextInt(5) - random.nextInt(5);
                k1 += random.nextInt(5) - random.nextInt(5);
                while (j1 < chunkX || j1 >= chunkX + sizeX || k1 < chunkZ || k1 >= chunkZ + sizeZ)
                {
                    j1 = (l1 + random.nextInt(5)) - random.nextInt(5);
                    k1 = (i2 + random.nextInt(5)) - random.nextInt(5);
                }
            }
        }
    }
}

} // namespace RevisionEngine
