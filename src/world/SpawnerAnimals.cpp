#include "world/SpawnerAnimals.h"

#include "world/BiomeGenBase.h"
#include "world/ChunkCoordIntPair.h"
#include "world/ChunkPosition.h"
#include "entity/Entity.h"
#include "entity/EntityAnimal.h"
#include "entity/EntityLiving.h"
#include "entity/EntityList.h"
#include "entity/EntityMob.h"
#include "entity/EntityPlayer.h"
#include "entity/EntitySheep.h"
#include "entity/EntitySkeleton.h"
#include "entity/EntitySpider.h"
#include "entity/EntityWaterMob.h"
#include "entity/EnumCreatureType.h"
#include "entity/IMob.h"
#include "block/Material.h"
#include "world/SpawnListEntry.h"
#include "world/World.h"
#include "world/WorldChunkManager.h"
#include "common/WeightedRandom.h"
#include "common/WeightedRandomChoice.h"
#include "util/MathHelper.h"
#include "util/Random.h"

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
