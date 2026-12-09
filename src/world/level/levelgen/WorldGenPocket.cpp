#include "world/level/levelgen/WorldGenPocket.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockCactus.h"
#include "world/level/block/BlockFire.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/block/BlockLeaves.h"
#include "world/level/block/BlockFlower.h"
#include "world/level/block/BlockReed.h"
#include "world/level/block/BlockSand.h"
#include "world/level/material/Material.h"
#include "world/entity/EnumCreatureType.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "world/level/biome/BiomeGenBase.h"
#include "world/level/biome/BiomeEndDecorator.h"
#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/EmptyChunk.h"
#include "world/level/EnumWorldSize.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/entity/SpawnListEntry.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <vector>

namespace RevisionEngine
{

namespace
{

constexpr int POCKET_HEIGHT = 128;
constexpr int POCKET_WATER_HEIGHT = 64;


std::array<ClimateBiome*, 11> pocketBiomes{};
bool pocketBiomesInitialized = false;

BiomeGenBase* pocketBiome(ClimateBiomeKind kind)
{
    return pocketBiomes[static_cast<std::size_t>(kind) - static_cast<std::size_t>(ClimateBiomeKind::POCKET_RAINFOREST)];
}

void addPocketSpawn(std::vector<SpawnListEntry*>& list, const char* name, int weight, int min, int max)
{
    list.push_back(new SpawnListEntry(name, weight, min, max));
}

void configurePocketSpawns(BiomeGenBase* biome)
{
    biome->spawnableMonsterList.clear();
    biome->spawnableCreatureList.clear();
    biome->spawnableWaterCreatureList.clear();
    biome->spawnableCaveCreatureList.clear();

    addPocketSpawn(biome->spawnableCreatureList, "Sheep", 12, 2, 3);
    addPocketSpawn(biome->spawnableCreatureList, "Pig", 10, 1, 3);
    addPocketSpawn(biome->spawnableCreatureList, "Chicken", 10, 2, 4);
    addPocketSpawn(biome->spawnableCreatureList, "Cow", 8, 2, 3);

    addPocketSpawn(biome->spawnableMonsterList, "Spider", 8, 2, 3);
    addPocketSpawn(biome->spawnableMonsterList, "Zombie", 12, 2, 4);
    addPocketSpawn(biome->spawnableMonsterList, "Skeleton", 6, 1, 3);
    addPocketSpawn(biome->spawnableMonsterList, "Creeper", 4, 1, 1);
    // Keep the default-world spawn set available in the Pocket feature.
    addPocketSpawn(biome->spawnableMonsterList, "Slime", 10, 4, 4);
    addPocketSpawn(biome->spawnableMonsterList, "Enderman", 1, 1, 4);
    addPocketSpawn(biome->spawnableWaterCreatureList, "Squid", 10, 4, 4);
}

BiomeGenBase* pocketClimateBiome(float temperature, float downfall)
{
    downfall *= temperature;
    if (temperature < 0.1f) return pocketBiome(ClimateBiomeKind::POCKET_TUNDRA);
    if (downfall < 0.2f)
    {
        if (temperature < 0.5f) return pocketBiome(ClimateBiomeKind::POCKET_TUNDRA);
        if (temperature < 0.95f) return pocketBiome(ClimateBiomeKind::POCKET_SAVANNA);
        return pocketBiome(ClimateBiomeKind::POCKET_DESERT);
    }
    if (downfall > 0.5f && temperature < 0.7f) return pocketBiome(ClimateBiomeKind::POCKET_SWAMPLAND);
    if (temperature < 0.5f) return pocketBiome(ClimateBiomeKind::POCKET_TAIGA);
    if (temperature < 0.97f)
    {
        return downfall < 0.35f ? pocketBiome(ClimateBiomeKind::POCKET_SHRUBLAND) : pocketBiome(ClimateBiomeKind::POCKET_FOREST);
    }
    if (downfall < 0.45f) return pocketBiome(ClimateBiomeKind::POCKET_PLAINS);
    if (downfall < 0.9f) return pocketBiome(ClimateBiomeKind::POCKET_SEASONAL_FOREST);
    return pocketBiome(ClimateBiomeKind::POCKET_RAINFOREST);
}

ClimateBiomeKind pocketKind(BiomeGenBase* biome)
{
    return static_cast<ClimateBiome*>(biome)->kind;
}

enum class PocketTreeKind
{
    NORMAL,
    BIRCH,
    PINE,
    SPRUCE
};

PocketTreeKind pocketTreeForBiome(BiomeGenBase* biome, PocketRandom& random)
{
    switch (pocketKind(biome))
    {
        case ClimateBiomeKind::POCKET_FOREST:
            if (random.nextInt(5) == 0)
            {
                return PocketTreeKind::BIRCH;
            }
            // Pocket's BasicTree branch is commented out, but its random draw
            // is still made before the normal tree is selected.
            if (random.nextInt(3) == 0)
            {
            }
            return PocketTreeKind::NORMAL;
        case ClimateBiomeKind::POCKET_RAINFOREST:
            // if (random.nextInt(3) == 0) return new BasicTree();
            random.nextInt(3);
            return PocketTreeKind::NORMAL;
        case ClimateBiomeKind::POCKET_TAIGA:
            return random.nextInt(3) == 0 ? PocketTreeKind::PINE : PocketTreeKind::SPRUCE;
        default:
            // if (random.nextInt(10) == 0) return new BasicTree();
            random.nextInt(10);
            return PocketTreeKind::NORMAL;
    }
}

void placePocketTree(World* world, PocketRandom& random, int type, int x, int y, int z)
{
    const int leavesId = Block::leaves->blockID;
    const int woodId = Block::wood->blockID;

    if (type == static_cast<int>(PocketTreeKind::NORMAL) || type == static_cast<int>(PocketTreeKind::BIRCH))
    {
        const bool birch = type == static_cast<int>(PocketTreeKind::BIRCH);
        const int height = random.nextInt(3) + (birch ? 5 : 4);
        if (y < 1 || y + height + 1 > POCKET_HEIGHT) return;
        bool free = true;
        for (int yy = y; yy <= y + 1 + height && free; yy++)
        {
            int radius = 1;
            if (yy == y) radius = 0;
            if (yy >= y + 1 + height - 2) radius = 2;
            for (int xx = x - radius; xx <= x + radius && free; xx++)
            {
                for (int zz = z - radius; zz <= z + radius && free; zz++)
                {
                    if (yy >= 0 && yy < POCKET_HEIGHT)
                    {
                        int block = world->getBlockId(xx, yy, zz);
                        if (block != 0 && block != leavesId) free = false;
                    }
                    else
                    {
                        free = false;
                    }
                }
            }
        }
        if (!free) return;
        int below = world->getBlockId(x, y - 1, z);
        if ((below != Block::grass->blockID && below != Block::dirt->blockID) || y >= POCKET_HEIGHT - height - 1) return;

        world->setBlock(x, y - 1, z, Block::dirt->blockID);
        for (int yy = y - 3 + height; yy <= y + height; yy++)
        {
            int yo = yy - (y + height);
            int offset = 1 - yo / 2;
            for (int xx = x - offset; xx <= x + offset; xx++)
            {
                int xo = xx - x;
                for (int zz = z - offset; zz <= z + offset; zz++)
                {
                    int zo = zz - z;
                    if (std::abs(xo) == offset && std::abs(zo) == offset &&
                        (random.nextInt(2) == 0 || yo == 0))
                    {
                        continue;
                    }
                    if (!Block::opaqueCubeLookup[static_cast<std::size_t>(world->getBlockId(xx, yy, zz))])
                    {
                        world->setBlockAndMetadata(xx, yy, zz, leavesId, birch ? 2 : 0);
                    }
                }
            }
        }
        for (int hh = 0; hh < height; hh++)
        {
            int block = world->getBlockId(x, y + hh, z);
            if (block == 0 || block == leavesId)
            {
                world->setBlockAndMetadata(x, y + hh, z, woodId, birch ? 2 : 0);
            }
        }
        return;
    }

    if (type == static_cast<int>(PocketTreeKind::PINE))
    {
        int height = random.nextInt(5) + 7;
        int trunkHeight = height - random.nextInt(2) - 3;
        int topHeight = height - trunkHeight;
        int topRadius = 1 + random.nextInt(topHeight + 1);
        if (y < 1 || y + height + 1 > POCKET_HEIGHT) return;
        bool free = true;
        for (int yy = y; yy <= y + 1 + height && free; yy++)
        {
            int radius = (yy - y) < trunkHeight ? 0 : topRadius;
            for (int xx = x - radius; xx <= x + radius && free; xx++)
            {
                for (int zz = z - radius; zz <= z + radius && free; zz++)
                {
                    if (yy >= 0 && yy < POCKET_HEIGHT)
                    {
                        int block = world->getBlockId(xx, yy, zz);
                        if (block != 0 && block != leavesId) free = false;
                    }
                    else
                    {
                        free = false;
                    }
                }
            }
        }
        if (!free) return;
        int below = world->getBlockId(x, y - 1, z);
        if ((below != Block::grass->blockID && below != Block::dirt->blockID) || y >= POCKET_HEIGHT - height - 1) return;
        world->setBlock(x, y - 1, z, Block::dirt->blockID);
        int currentRadius = 0;
        for (int yy = y + height; yy >= y + trunkHeight; yy--)
        {
            for (int xx = x - currentRadius; xx <= x + currentRadius; xx++)
            {
                int xo = xx - x;
                for (int zz = z - currentRadius; zz <= z + currentRadius; zz++)
                {
                    int zo = zz - z;
                    if (std::abs(xo) == currentRadius && std::abs(zo) == currentRadius && currentRadius > 0)
                    {
                        continue;
                    }
                    if (!Block::opaqueCubeLookup[static_cast<std::size_t>(world->getBlockId(xx, yy, zz))])
                    {
                        world->setBlockAndMetadata(xx, yy, zz, leavesId, 1);
                    }
                }
            }
            if (currentRadius >= 1 && yy == y + trunkHeight + 1)
            {
                currentRadius -= 1;
            }
            else if (currentRadius < topRadius)
            {
                currentRadius += 1;
            }
        }
        for (int hh = 0; hh < height - 1; hh++)
        {
            int block = world->getBlockId(x, y + hh, z);
            if (block == 0 || block == leavesId)
            {
                world->setBlockAndMetadata(x, y + hh, z, woodId, 1);
            }
        }
        return;
    }

    if (type == static_cast<int>(PocketTreeKind::SPRUCE))
    {
        int height = random.nextInt(4) + 6;
        int trunkHeight = 1 + random.nextInt(2);
        int topHeight = height - trunkHeight;
        int leafRadius = 2 + random.nextInt(2);
        if (y < 1 || y + height + 1 > POCKET_HEIGHT) return;
        bool free = true;
        for (int yy = y; yy <= y + 1 + height && free; yy++)
        {
            int radius = (yy - y) < trunkHeight ? 0 : leafRadius;
            for (int xx = x - radius; xx <= x + radius && free; xx++)
            {
                for (int zz = z - radius; zz <= z + radius && free; zz++)
                {
                    if (yy >= 0 && yy < POCKET_HEIGHT)
                    {
                        int block = world->getBlockId(xx, yy, zz);
                        if (block != 0 && block != leavesId) free = false;
                    }
                    else
                    {
                        free = false;
                    }
                }
            }
        }
        if (!free) return;
        int below = world->getBlockId(x, y - 1, z);
        if ((below != Block::grass->blockID && below != Block::dirt->blockID) || y >= POCKET_HEIGHT - height - 1) return;
        world->setBlock(x, y - 1, z, Block::dirt->blockID);
        int currentRadius = random.nextInt(2);
        int maxRadius = 1;
        int minRadius = 0;
        for (int heightPos = 0; heightPos <= topHeight; heightPos++)
        {
            int yy = y + height - heightPos;
            for (int xx = x - currentRadius; xx <= x + currentRadius; xx++)
            {
                int xo = xx - x;
                for (int zz = z - currentRadius; zz <= z + currentRadius; zz++)
                {
                    int zo = zz - z;
                    if (std::abs(xo) == currentRadius && std::abs(zo) == currentRadius && currentRadius > 0)
                    {
                        continue;
                    }
                    if (!Block::opaqueCubeLookup[static_cast<std::size_t>(world->getBlockId(xx, yy, zz))])
                    {
                        world->setBlockAndMetadata(xx, yy, zz, leavesId, 1);
                    }
                }
            }
            if (currentRadius >= maxRadius)
            {
                currentRadius = minRadius;
                minRadius = 1;
                maxRadius += 1;
                if (maxRadius > leafRadius) maxRadius = leafRadius;
            }
            else
            {
                currentRadius += 1;
            }
        }
        int topOffset = random.nextInt(3);
        for (int hh = 0; hh < height - topOffset; hh++)
        {
            int block = world->getBlockId(x, y + hh, z);
            if (block == 0 || block == leavesId)
            {
                world->setBlockAndMetadata(x, y + hh, z, woodId, 1);
            }
        }
    }
}

void placePocketFlower(World* world, PocketRandom& random, int block, int x, int y, int z)
{
    for (int i = 0; i < 64; i++)
    {
        int px = x + random.nextInt(8) - random.nextInt(8);
        int py = y + random.nextInt(4) - random.nextInt(4);
        int pz = z + random.nextInt(8) - random.nextInt(8);
        if (world->isAirBlock(px, py, pz))
        {
            auto* flower = dynamic_cast<BlockFlower*>(Block::blocksList[static_cast<std::size_t>(block)]);
            if (flower != nullptr && flower->canBlockStay(world, px, py, pz))
            {
                world->setBlock(px, py, pz, block);
            }
        }
    }
}

void placePocketReed(World* world, PocketRandom& random, int x, int y, int z)
{
    for (int i = 0; i < 20; i++)
    {
        int px = x + random.nextInt(4) - random.nextInt(4);
        int pz = z + random.nextInt(4) - random.nextInt(4);
        if (!world->isAirBlock(px, y, pz))
        {
            continue;
        }
        if (world->getBlockMaterial(px - 1, y - 1, pz) == Material::water || world->getBlockMaterial(px + 1, y - 1, pz) == Material::water || world->getBlockMaterial(px, y - 1, pz - 1) == Material::water || world->getBlockMaterial(px, y - 1, pz + 1) == Material::water)
        {
            int height = 2 + random.nextInt(random.nextInt(3) + 1);
            for (int yy = 0; yy < height; yy++)
            {
                if (static_cast<BlockReed*>(Block::reed)->canBlockStay(world, px, y + yy, pz))
                {
                    world->setBlock(px, y + yy, pz, Block::reed->blockID);
                }
            }
        }
    }
}

void placePocketCactus(World* world, PocketRandom& random, int x, int y, int z)
{
    for (int i = 0; i < 10; i++)
    {
        int px = x + random.nextInt(8) - random.nextInt(8);
        int py = y + random.nextInt(4) - random.nextInt(4);
        int pz = z + random.nextInt(8) - random.nextInt(8);
        if (world->isAirBlock(px, py, pz))
        {
            int height = 1 + random.nextInt(random.nextInt(3) + 1);
            for (int yy = 0; yy < height; yy++)
            {
                if (static_cast<BlockCactus*>(Block::cactus)->canBlockStay(world, px, py + yy, pz))
                {
                    world->setBlock(px, py + yy, pz, Block::cactus->blockID);
                }
            }
        }
    }
}

void placePocketOre(World* world, PocketRandom& random, int block, int count, int x, int y, int z)
{
    float direction = random.nextFloat() * 3.141593f;
    float x0 = x + 8 + std::sin(direction) * count / 8.0f;
    float x1 = x + 8 - std::sin(direction) * count / 8.0f;
    float z0 = z + 8 + std::cos(direction) * count / 8.0f;
    float z1 = z + 8 - std::cos(direction) * count / 8.0f;
    float y0 = static_cast<float>(y + random.nextInt(3) + 2);
    float y1 = static_cast<float>(y + random.nextInt(3) + 2);
    for (int d = 0; d <= count; d++)
    {
        float fraction = static_cast<float>(d);
        float xx = x0 + (x1 - x0) * fraction / count;
        float yy = y0 + (y1 - y0) * fraction / count;
        float zz = z0 + (z1 - z0) * fraction / count;
        float spread = random.nextFloat() * count / 16.0f;
        float rx = (std::sin(d * 3.141593f / count) + 1.0f) * spread + 1.0f;
        float ry = (std::sin(d * 3.141593f / count) + 1.0f) * spread + 1.0f;
        int minX = static_cast<int>(xx - rx / 2.0f);
        int minY = static_cast<int>(yy - ry / 2.0f);
        int minZ = static_cast<int>(zz - rx / 2.0f);
        int maxX = static_cast<int>(xx + rx / 2.0f);
        int maxY = static_cast<int>(yy + ry / 2.0f);
        int maxZ = static_cast<int>(zz + rx / 2.0f);
        for (int bx = minX; bx <= maxX; bx++)
        {
            float nx = (bx + 0.5f - xx) / (rx / 2.0f);
            if (nx * nx >= 1.0f) continue;
            for (int by = minY; by <= maxY; by++)
            {
                float ny = (by + 0.5f - yy) / (ry / 2.0f);
                if (nx * nx + ny * ny >= 1.0f) continue;
                for (int bz = minZ; bz <= maxZ; bz++)
                {
                    float nz = (bz + 0.5f - zz) / (rx / 2.0f);
                    if (nx * nx + ny * ny + nz * nz < 1.0f &&
                        world->getBlockId(bx, by, bz) == Block::stone->blockID)
                    {
                        world->setBlock(bx, by, bz, block);
                    }
                }
            }
        }
    }
}

void placePocketClay(World* world, PocketRandom& random, int count, int x, int y, int z)
{
    if (world->getBlockMaterial(x, y, z) != Material::water) return;
    float direction = random.nextFloat() * 3.141593f;
    float x0 = x + 8 + std::sin(direction) * count / 8.0f;
    float x1 = x + 8 - std::sin(direction) * count / 8.0f;
    float z0 = z + 8 + std::cos(direction) * count / 8.0f;
    float z1 = z + 8 - std::cos(direction) * count / 8.0f;
    float y0 = static_cast<float>(y + random.nextInt(3) + 2);
    float y1 = static_cast<float>(y + random.nextInt(3) + 2);
    for (int d = 0; d <= count; d++)
    {
        float xx = x0 + (x1 - x0) * d / count;
        float yy = y0 + (y1 - y0) * d / count;
        float zz = z0 + (z1 - z0) * d / count;
        float spread = random.nextFloat() * static_cast<float>(count >> 4);
        float radius = (std::sin(d * 3.141593f / count) + 1.0f) * spread + 1.0f;
        for (int bx = static_cast<int>(xx - radius / 2); bx <= static_cast<int>(xx + radius * 0.5f); bx++)
        {
            for (int by = static_cast<int>(yy - radius / 2); by <= static_cast<int>(yy + radius * 0.5f); by++)
            {
                for (int bz = static_cast<int>(zz - radius / 2); bz <= static_cast<int>(zz + radius * 0.5f); bz++)
                {
                    float nx = (bx + 0.5f - xx) / (radius * 0.5f);
                    float ny = (by + 0.5f - yy) / (radius * 0.5f);
                    float nz = (bz + 0.5f - zz) / (radius * 0.5f);
                    if (nx * nx + ny * ny + nz * nz < 1.0f &&
                        world->getBlockId(bx, by, bz) == Block::sand->blockID)
                    {
                        world->setBlock(bx, by, bz, Block::blockClay->blockID);
                    }
                }
            }
        }
    }
}

void placePocketSpring(World* world, int block, int x, int y, int z)
{
    if (world->getBlockId(x, y + 1, z) != Block::stone->blockID) return;
    if (world->getBlockId(x, y - 1, z) != Block::stone->blockID) return;
    int current = world->getBlockId(x, y, z);
    if (current != 0 && current != Block::stone->blockID) return;
    int stone = 0;
    if (world->getBlockId(x - 1, y, z) == Block::stone->blockID) stone++;
    if (world->getBlockId(x + 1, y, z) == Block::stone->blockID) stone++;
    if (world->getBlockId(x, y, z - 1) == Block::stone->blockID) stone++;
    if (world->getBlockId(x, y, z + 1) == Block::stone->blockID) stone++;
    int holes = 0;
    if (world->isAirBlock(x - 1, y, z)) holes++;
    if (world->isAirBlock(x + 1, y, z)) holes++;
    if (world->isAirBlock(x, y, z - 1)) holes++;
    if (world->isAirBlock(x, y, z + 1)) holes++;
    if (stone == 3 && holes == 1)
    {
        world->setBlock(x, y, z, block);
    }
}

class PocketHellCaves
{
public:
    void generate(World* world, int chunkX, int chunkZ, std::uint8_t* blocks)
    {
        random.setSeed(world->getWorldSeed());
        const std::int32_t xSeed = random.nextLong();
        const std::int32_t zSeed = random.nextLong();
        for (int cx = chunkX - 8; cx <= chunkX + 8; cx++)
        {
            for (int cz = chunkZ - 8; cz <= chunkZ + 8; cz++)
            {
                random.setSeed(static_cast<std::int64_t>(cx) * xSeed + static_cast<std::int64_t>(cz) * zSeed ^ world->getWorldSeed());
                int count = random.nextInt(random.nextInt(10) + 1) + 1;
                if (random.nextInt(5) != 0)
                {
                    count = 0;
                }
                for (int n = 0; n < count; n++)
                {
                    const double x = cx * 16 + random.nextInt(16);
                    const double y = random.nextInt(world->worldHeight);
                    const double z = cz * 16 + random.nextInt(16);
                    const float yaw = random.nextFloat() * 3.14159265f * 2.0f;
                    const float pitch = (random.nextFloat() - 0.5f) * 1.5f;
                    const float radius = 1.0f + random.nextFloat() * 2.5f;
                    carve(world, chunkX, chunkZ, blocks, x, y, z, yaw, pitch, radius);
                }
            }
        }
    }

private:
    void carve(World* world, int chunkX, int chunkZ, std::uint8_t* blocks, double x, double y, double z, float yaw, float pitch, float radius)
    {
        const int steps = 20 + random.nextInt(45);
        for (int step = 0; step < steps; step++)
        {
            const float swell = 1.0f + RevisionEngine::util::MathHelper::sin(static_cast<float>(step) * 3.14159265f / static_cast<float>(steps)) * radius;
            const double rx = swell;
            const double ry = swell * 0.62;
            const int minX = static_cast<int>(std::floor(x - rx));
            const int maxX = static_cast<int>(std::ceil(x + rx));
            const int minY = static_cast<int>(std::floor(y - ry));
            const int maxY = static_cast<int>(std::ceil(y + ry));
            const int minZ = static_cast<int>(std::floor(z - rx));
            const int maxZ = static_cast<int>(std::ceil(z + rx));
            for (int bx = minX; bx <= maxX; bx++)
            {
                const int lx = bx - chunkX * 16;
                if (lx < 0 || lx >= 16)
                {
                    continue;
                }
                for (int bz = minZ; bz <= maxZ; bz++)
                {
                    const int lz = bz - chunkZ * 16;
                    if (lz < 0 || lz >= 16)
                    {
                        continue;
                    }
                    for (int by = minY; by <= maxY; by++)
                    {
                        if (by < 2 || by >= world->worldHeight - 1)
                        {
                            continue;
                        }
                        const double nx = (bx + 0.5 - x) / rx;
                        const double ny = (by + 0.5 - y) / ry;
                        const double nz = (bz + 0.5 - z) / rx;
                        if (nx * nx + ny * ny + nz * nz >= 1.0)
                        {
                            continue;
                        }
                        const int offset = (lx * 16 + lz) * world->worldHeight + by;
                        const std::uint8_t old = blocks[offset];
                        if (old == Block::netherrack->blockID ||
                            old == Block::dirt->blockID ||
                            old == Block::grass->blockID)
                        {
                            blocks[offset] = by < 10 ? static_cast<std::uint8_t>(Block::lavaMoving->blockID) : 0;
                        }
                    }
                }
            }
            x += RevisionEngine::util::MathHelper::cos(yaw) * RevisionEngine::util::MathHelper::cos(pitch) * 1.3;
            y += RevisionEngine::util::MathHelper::sin(pitch) * 1.3;
            z += RevisionEngine::util::MathHelper::sin(yaw) * RevisionEngine::util::MathHelper::cos(pitch) * 1.3;
            yaw += (random.nextFloat() - 0.5f) * 0.5f;
            pitch += (random.nextFloat() - 0.5f) * 0.25f;
            if (pitch < -1.45f) pitch = -1.45f;
            if (pitch > 1.45f) pitch = 1.45f;
            if (y < 6.0)
            {
                pitch = std::fabs(pitch) * 0.5f + 0.1f;
            }
            if (y > world->worldHeight - 16)
            {
                pitch = -std::fabs(pitch) * 0.5f - 0.1f;
            }
        }
    }

    PocketRandom random;
};

} // namespace

void initializePocketBiomes()
{
    if (pocketBiomesInitialized)
    {
        return;
    }
    pocketBiomesInitialized = true;
    auto make = [](ClimateBiomeKind kind, int id, const char* name, int colour, int leaf, int top, int filler, float temperature, float rainfall) {return new ClimateBiome(id, kind, name, colour, leaf, top, filler, temperature, rainfall);
    };
    pocketBiomes[0] = make(ClimateBiomeKind::POCKET_RAINFOREST, 144, "Pocket Rainforest", 0x08fa36, 0x1ff458, Block::grass->blockID, Block::dirt->blockID, 0.95f, 0.9f);
    pocketBiomes[1] = make(ClimateBiomeKind::POCKET_SWAMPLAND, 145, "Pocket Swampland", 0x07f9b2, 0x8baf48, Block::grass->blockID, Block::dirt->blockID, 0.8f, 0.9f);
    pocketBiomes[2] = make(ClimateBiomeKind::POCKET_SEASONAL_FOREST, 146, "Pocket Seasonal Forest", 0x9be023, 0x4ee031, Block::grass->blockID, Block::dirt->blockID, 0.7f, 0.7f);
    pocketBiomes[3] = make(ClimateBiomeKind::POCKET_FOREST, 147, "Pocket Forest", 0x056621, 0x4eba31, Block::grass->blockID, Block::dirt->blockID, 0.7f, 0.8f);
    pocketBiomes[4] = make(ClimateBiomeKind::POCKET_SAVANNA, 148, "Pocket Savanna", 0xd9e023, 0x4ee031, Block::grass->blockID, Block::dirt->blockID, 0.6f, 0.2f);
    pocketBiomes[5] = make(ClimateBiomeKind::POCKET_SHRUBLAND, 149, "Pocket Shrubland", 0xa1ad20, 0x4ee031, Block::grass->blockID, Block::dirt->blockID, 0.6f, 0.4f);
    pocketBiomes[6] = make(ClimateBiomeKind::POCKET_TAIGA, 150, "Pocket Taiga", 0x2eb153, 0x7bb731, Block::grass->blockID, Block::dirt->blockID, 0.3f, 0.8f);
    pocketBiomes[7] = make(ClimateBiomeKind::POCKET_DESERT, 151, "Pocket Desert", 0xfa9418, 0xc4d339, Block::sand->blockID, Block::sand->blockID, 0.95f, 0.1f);
    pocketBiomes[8] = make(ClimateBiomeKind::POCKET_PLAINS, 152, "Pocket Plains", 0xffd910, 0x4ee031, Block::grass->blockID, Block::dirt->blockID, 0.8f, 0.4f);
    pocketBiomes[9] = make(ClimateBiomeKind::POCKET_ICE_DESERT, 153, "Pocket Ice Desert", 0xffed93, 0xc4d339, Block::sand->blockID, Block::sand->blockID, 0.1f, 0.1f);
    pocketBiomes[10] = make(ClimateBiomeKind::POCKET_TUNDRA, 154, "Pocket Tundra", 0x57ebf9, 0xc4d339, Block::grass->blockID, Block::dirt->blockID, 0.1f, 0.3f);

    for (ClimateBiome* biome : pocketBiomes)
    {
        configurePocketSpawns(biome);
    }
    // Biome::initBiomes clears land friendlies for these two climates
    // while leaving their enemy lists intact.
    pocketBiomes[7]->spawnableCreatureList.clear();
    pocketBiomes[9]->spawnableCreatureList.clear();
    // Default-world wolves live in forests and taigas; Pocket exposes the
    // same climates, so keep them eligible there too.
    addPocketSpawn(pocketBiomes[3]->spawnableCreatureList, "Wolf", 5, 4, 4);
    addPocketSpawn(pocketBiomes[6]->spawnableCreatureList, "Wolf", 8, 4, 4);
}

PocketRandom::PocketRandom() : mti(N + 1), seedValue(5489), haveNextNextGaussian(false), nextNextGaussian(0.0f)
{
    initGenrand(5489U);
}

PocketRandom::PocketRandom(std::int64_t seed) : mti(N + 1), seedValue(seed), haveNextNextGaussian(false), nextNextGaussian(0.0f)
{
    initGenrand(static_cast<std::uint32_t>(seed));
}

void PocketRandom::setSeed(std::int64_t seed)
{
    seedValue = seed;
    mti = N + 1;
    haveNextNextGaussian = false;
    nextNextGaussian = 0.0f;
    initGenrand(static_cast<std::uint32_t>(seed));
}

std::int64_t PocketRandom::getSeed() const
{
    return seedValue;
}

void PocketRandom::initGenrand(std::uint32_t seed)
{
    mt[0] = seed;
    for (mti = 1; mti < N; mti++)
    {
        mt[mti] = static_cast<std::uint32_t>(1812433253U * (mt[mti - 1] ^ (mt[mti - 1] >> 30)) + static_cast<std::uint32_t>(mti));
    }
}

std::uint32_t PocketRandom::genrandInt32()
{
    static const std::uint32_t mag01[2] = {0U, 0x9908b0dfU};
    if (mti >= N)
    {
        if (mti == N + 1)
        {
            initGenrand(5489U);
        }
        int kk = 0;
        for (; kk < N - M; ++kk)
        {
            std::uint32_t y = (mt[kk] & 0x80000000U) | (mt[kk + 1] & 0x7fffffffU);
            mt[kk] = mt[kk + M] ^ (y >> 1) ^ mag01[y & 1U];
        }
        for (; kk < N - 1; ++kk)
        {
            std::uint32_t y = (mt[kk] & 0x80000000U) | (mt[kk + 1] & 0x7fffffffU);
            mt[kk] = mt[kk + (M - N)] ^ (y >> 1) ^ mag01[y & 1U];
        }
        std::uint32_t y = (mt[N - 1] & 0x80000000U) | (mt[0] & 0x7fffffffU);
        mt[N - 1] = mt[M - 1] ^ (y >> 1) ^ mag01[y & 1U];
        mti = 0;
    }
    std::uint32_t y = mt[mti++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9d2c5680U;
    y ^= (y << 15) & 0xefc60000U;
    y ^= (y >> 18);
    return y;
}

bool PocketRandom::nextBoolean()
{
    return (genrandInt32() & 0x8000000U) > 0;
}

float PocketRandom::nextFloat()
{
    return static_cast<float>(genrandInt32() * (1.0 / 4294967296.0));
}

double PocketRandom::nextDouble()
{
    return genrandInt32() * (1.0 / 4294967296.0);
}

int PocketRandom::nextInt()
{
    return static_cast<int>(genrandInt32() >> 1);
}

int PocketRandom::nextInt(int n)
{
    return n <= 0 ? 0 : static_cast<int>(genrandInt32() % static_cast<std::uint32_t>(n));
}

int PocketRandom::nextLong()
{
    return static_cast<int>(genrandInt32() >> 1);
}

int PocketRandom::nextLong(int n)
{
    return n <= 0 ? 0 : static_cast<int>(genrandInt32() % static_cast<std::uint32_t>(n));
}

float PocketRandom::nextGaussian()
{
    if (haveNextNextGaussian)
    {
        haveNextNextGaussian = false;
        return nextNextGaussian;
    }
    float v1 = 0.0f;
    float v2 = 0.0f;
    float s = 0.0f;
    do
    {
        v1 = 2.0f * nextFloat() - 1.0f;
        v2 = 2.0f * nextFloat() - 1.0f;
        s = v1 * v1 + v2 * v2;
    } while (s >= 1.0f || s == 0.0f);
    float multiplier = std::sqrt(-2.0f * std::log(s) / s);
    nextNextGaussian = v2 * multiplier;
    haveNextNextGaussian = true;
    return v1 * multiplier;
}

PocketImprovedNoise::PocketImprovedNoise(PocketRandom& random)
{
    xo = random.nextFloat() * 256.0f;
    yo = random.nextFloat() * 256.0f;
    zo = random.nextFloat() * 256.0f;
    for (int i = 0; i < 256; i++) p[i] = i;
    for (int i = 0; i < 256; i++)
    {
        int j = random.nextInt(256 - i) + i;
        std::swap(p[i], p[j]);
        p[i + 256] = p[i];
    }
}

float PocketImprovedNoise::lerp(float t, float a, float b)
{
    return a + t * (b - a);
}

float PocketImprovedNoise::grad2(int hash, float x, float z)
{
    int h = hash & 15;
    float u = (1 - ((h & 8) >> 3)) * x;
    float v = h < 4 ? 0.0f : (h == 12 || h == 14 ? x : z);
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

float PocketImprovedNoise::grad(int hash, float x, float y, float z)
{
    int h = hash & 15;
    float u = h < 8 ? x : y;
    float v = h < 4 ? y : (h == 12 || h == 14 ? x : z);
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

float PocketImprovedNoise::noise(float x, float y, float z)
{
    x += xo;
    y += yo;
    z += zo;
    int xf = static_cast<int>(x);
    int yf = static_cast<int>(y);
    int zf = static_cast<int>(z);
    if (x < xf) xf--;
    if (y < yf) yf--;
    if (z < zf) zf--;
    int X = xf & 255;
    int Y = yf & 255;
    int Z = zf & 255;
    x -= xf;
    y -= yf;
    z -= zf;
    float u = x * x * x * (x * (x * 6.0f - 15.0f) + 10.0f);
    float v = y * y * y * (y * (y * 6.0f - 15.0f) + 10.0f);
    float w = z * z * z * (z * (z * 6.0f - 15.0f) + 10.0f);
    int A = p[X] + Y;
    int AA = p[A] + Z;
    int AB = p[A + 1] + Z;
    int B = p[X + 1] + Y;
    int BA = p[B] + Z;
    int BB = p[B + 1] + Z;
    return lerp(w, lerp(v, lerp(u, grad(p[AA], x, y, z), grad(p[BA], x - 1.0f, y, z)), lerp(u, grad(p[AB], x, y - 1.0f, z), grad(p[BB], x - 1.0f, y - 1.0f, z))), lerp(v, lerp(u, grad(p[AA + 1], x, y, z - 1.0f), grad(p[BA + 1], x - 1.0f, y, z - 1.0f)), lerp(u, grad(p[AB + 1], x, y - 1.0f, z - 1.0f), grad(p[BB + 1], x - 1.0f, y - 1.0f, z - 1.0f))));
}

float PocketImprovedNoise::getValue(float x, float y)
{
    return noise(x, y, 0.0f);
}

float PocketImprovedNoise::getValue(float x, float y, float z)
{
    return noise(x, y, z);
}

void PocketImprovedNoise::add(float* buffer, float x, float y, float z, int xSize, int ySize, int zSize, float xScale, float yScale, float zScale, float pow)
{
    if (ySize == 1)
    {
        int index = 0;
        const float inverseScale = 1.0f / pow;
        for (int xx = 0; xx < xSize; xx++)
        {
            float px = (x + xx) * xScale + xo;
            int xf = static_cast<int>(px);
            if (px < xf) xf--;
            int X = xf & 255;
            px -= xf;
            float u = px * px * px * (px * (px * 6.0f - 15.0f) + 10.0f);
            for (int zz = 0; zz < zSize; zz++)
            {
                float pz = (z + zz) * zScale + zo;
                int zf = static_cast<int>(pz);
                if (pz < zf) zf--;
                int Z = zf & 255;
                pz -= zf;
                float w = pz * pz * pz * (pz * (pz * 6.0f - 15.0f) + 10.0f);
                int A = p[X];
                int AA = p[A] + Z;
                int B = p[X + 1];
                int BA = p[B] + Z;
                float v0 = lerp(u, grad2(p[AA], px, pz), grad(p[BA], px - 1.0f, 0.0f, pz));
                float v2 = lerp(u, grad(p[AA + 1], px, 0.0f, pz - 1.0f), grad(p[BA + 1], px - 1.0f, 0.0f, pz - 1.0f));
                buffer[index++] += lerp(w, v0, v2) * inverseScale;
            }
        }
        return;
    }

    int index = 0;
    const float inverseScale = 1.0f / pow;
    int yOld = -1;
    int A = 0;
    int AA = 0;
    int AB = 0;
    int B = 0;
    int BA = 0;
    int BB = 0;
    float vv0 = 0.0f;
    float vv1 = 0.0f;
    float vv2 = 0.0f;
    float vv3 = 0.0f;
    for (int xx = 0; xx < xSize; xx++)
    {
        float px = (x + xx) * xScale + xo;
        int xf = static_cast<int>(px);
        if (px < xf) xf--;
        int X = xf & 255;
        px -= xf;
        float u = px * px * px * (px * (px * 6.0f - 15.0f) + 10.0f);
        for (int zz = 0; zz < zSize; zz++)
        {
            float pz = (z + zz) * zScale + zo;
            int zf = static_cast<int>(pz);
            if (pz < zf) zf--;
            int Z = zf & 255;
            pz -= zf;
            float w = pz * pz * pz * (pz * (pz * 6.0f - 15.0f) + 10.0f);
            for (int yy = 0; yy < ySize; yy++)
            {
                float py = (y + yy) * yScale + yo;
                int yf = static_cast<int>(py);
                if (py < yf) yf--;
                int Y = yf & 255;
                py -= yf;
                float v = py * py * py * (py * (py * 6.0f - 15.0f) + 10.0f);
                if (yy == 0 || Y != yOld)
                {
                    yOld = Y;
                    A = p[X] + Y;
                    AA = p[A] + Z;
                    AB = p[A + 1] + Z;
                    B = p[X + 1] + Y;
                    BA = p[B] + Z;
                    BB = p[B + 1] + Z;
                    vv0 = lerp(u, grad(p[AA], px, py, pz), grad(p[BA], px - 1.0f, py, pz));
                    vv1 = lerp(u, grad(p[AB], px, py - 1.0f, pz), grad(p[BB], px - 1.0f, py - 1.0f, pz));
                    vv2 = lerp(u, grad(p[AA + 1], px, py, pz - 1.0f), grad(p[BA + 1], px - 1.0f, py, pz - 1.0f));
                    vv3 = lerp(u, grad(p[AB + 1], px, py - 1.0f, pz - 1.0f), grad(p[BB + 1], px - 1.0f, py - 1.0f, pz - 1.0f));
                }
                float v0 = lerp(v, vv0, vv1);
                float v1 = lerp(v, vv2, vv3);
                buffer[index++] += lerp(w, v0, v1) * inverseScale;
            }
        }
    }
}

PocketPerlinNoise::PocketPerlinNoise(PocketRandom& random, int count) : levels(count)
{
    noiseLevels.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; i++)
    {
        noiseLevels.push_back(std::make_unique<PocketImprovedNoise>(random));
    }
}

PocketPerlinNoise::~PocketPerlinNoise() = default;

float PocketPerlinNoise::getValue(float x, float y)
{
    float value = 0.0f;
    float pow = 1.0f;
    for (int i = 0; i < levels; i++)
    {
        value += noiseLevels[static_cast<std::size_t>(i)]->getValue(x * pow, y * pow) / pow;
        pow /= 2.0f;
    }
    return value;
}

float PocketPerlinNoise::getValue(float x, float y, float z)
{
    float value = 0.0f;
    float pow = 1.0f;
    for (int i = 0; i < levels; i++)
    {
        value += noiseLevels[static_cast<std::size_t>(i)]->getValue(x * pow, y * pow, z * pow) / pow;
        pow /= 2.0f;
    }
    return value;
}

float* PocketPerlinNoise::getRegion(float* buffer, float x, float y, float z, int xSize, int ySize, int zSize, float xScale, float yScale, float zScale)
{
    const std::size_t size = static_cast<std::size_t>(xSize) * static_cast<std::size_t>(ySize) * static_cast<std::size_t>(zSize);
    if (buffer == nullptr)
    {
        buffer = new float[size];
    }
    std::fill(buffer, buffer + size, 0.0f);
    float pow = 1.0f;
    for (int i = 0; i < levels; i++)
    {
        noiseLevels[static_cast<std::size_t>(i)]->add(buffer, x, y, z, xSize, ySize, zSize, xScale * pow, yScale * pow, zScale * pow, pow);
        pow /= 2.0f;
    }
    return buffer;
}

float* PocketPerlinNoise::getRegion(float* buffer, int x, int z, int xSize, int zSize, float xScale, float zScale, float unusedPow)
{
    (void)unusedPow;
    return getRegion(buffer, static_cast<float>(x), 10.0f, static_cast<float>(z), xSize, 1, zSize, xScale, 1.0f, zScale);
}

PocketBiomeSource::PocketBiomeSource(std::int64_t seed) : temperatureRandom(seed * 9871LL), downfallRandom(seed * 39811LL), noiseRandom(seed * 543321LL)
{
    initializePocketBiomes();
    temperatureMap = std::make_unique<PocketPerlinNoise>(temperatureRandom, 4);
    downfallMap = std::make_unique<PocketPerlinNoise>(downfallRandom, 4);
    noiseMap = std::make_unique<PocketPerlinNoise>(noiseRandom, 2);
    temperatures.assign(256, 0.0f);
    downfalls.assign(256, 0.0f);
    noises.assign(256, 0.0f);
    biomeBlock.assign(256, nullptr);
}

BiomeGenBase* PocketBiomeSource::getBiome(int x, int z)
{
    return getBiomeBlock(x, z, 1, 1)[0];
}

float* PocketBiomeSource::getTemperatureBlock(int x, int z, int width, int height)
{
    const std::size_t size = static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
    temperatures.resize(std::max(size, static_cast<std::size_t>(width) * static_cast<std::size_t>(width)));
    noises.resize(std::max(size, static_cast<std::size_t>(width) * static_cast<std::size_t>(width)));
    temperatureMap->getRegion(temperatures.data(), x, z, width, height, (2.0f * 1.0f) / 80.0f, (2.0f * 1.0f) / 80.0f, 0.25f);
    noiseMap->getRegion(noises.data(), x, z, width, height, 1.0f / 4.0f, 1.0f / 4.0f, 0.588f);
    int index = 0;
    for (int zz = 0; zz < width; zz++)
    {
        for (int xx = 0; xx < height; xx++)
        {
            float noise = noises[static_cast<std::size_t>(index)] * 1.1f + 0.5f;
            float split = 0.01f;
            float temperature = (temperatures[static_cast<std::size_t>(index)] * 0.15f + 0.7f) * (1.0f - split) + noise * split;
            temperature = 1.0f - (1.0f - temperature) * (1.0f - temperature);
            if (temperature < 0.0f) temperature = 0.0f;
            if (temperature > 1.0f) temperature = 1.0f;
            temperatures[static_cast<std::size_t>(index)] = temperature;
            index++;
        }
    }
    return temperatures.data();
}

BiomeGenBase** PocketBiomeSource::getBiomeBlock(int x, int z, int width, int height)
{
    const std::size_t regionSize = static_cast<std::size_t>(width) * static_cast<std::size_t>(width);
    temperatures.resize(std::max(regionSize, static_cast<std::size_t>(width) * static_cast<std::size_t>(height)));
    downfalls.resize(std::max(regionSize, static_cast<std::size_t>(width) * static_cast<std::size_t>(height)));
    noises.resize(std::max(regionSize, static_cast<std::size_t>(width) * static_cast<std::size_t>(height)));
    biomeBlock.resize(static_cast<std::size_t>(width) * static_cast<std::size_t>(height));
    temperatureMap->getRegion(temperatures.data(), x, z, width, width, (2.0f * 1.0f) / 80.0f, (2.0f * 1.0f) / 80.0f, 0.25f);
    downfallMap->getRegion(downfalls.data(), x, z, width, width, (2.0f * 1.0f) / 40.0f, (2.0f * 1.0f) / 40.0f, 0.3333f);
    noiseMap->getRegion(noises.data(), x, z, width, width, 1.0f / 4.0f, 1.0f / 4.0f, 0.588f);

    int index = 0;
    for (int zz = 0; zz < width; zz++)
    {
        for (int xx = 0; xx < height; xx++)
        {
            float noise = noises[static_cast<std::size_t>(index)] * 1.1f + 0.5f;
            float split = 0.01f;
            float temperature = (temperatures[static_cast<std::size_t>(index)] * 0.15f + 0.7f) * (1.0f - split) + noise * split;
            split = 0.002f;
            float downfall = (downfalls[static_cast<std::size_t>(index)] * 0.15f + 0.5f) * (1.0f - split) + noise * split;
            temperature = 1.0f - (1.0f - temperature) * (1.0f - temperature);
            if (temperature < 0.0f) temperature = 0.0f;
            if (downfall < 0.0f) downfall = 0.0f;
            if (temperature > 1.0f) temperature = 1.0f;
            if (downfall > 1.0f) downfall = 1.0f;
            temperatures[static_cast<std::size_t>(index)] = temperature;
            downfalls[static_cast<std::size_t>(index)] = downfall;
            biomeBlock[static_cast<std::size_t>(index)] = pocketClimateBiome(temperature, downfall);
            index++;
        }
    }
    return biomeBlock.data();
}

WorldChunkManagerPocket::WorldChunkManagerPocket(World* world) : WorldChunkManager(), source(world->getWorldSeed()), worldObj(world)
{
    std::vector<BiomeGenBase*>& spawn = getBiomesToSpawnIn();
    spawn.clear();
    spawn.push_back(pocketBiome(ClimateBiomeKind::POCKET_FOREST));
    spawn.push_back(pocketBiome(ClimateBiomeKind::POCKET_PLAINS));
    spawn.push_back(pocketBiome(ClimateBiomeKind::POCKET_TAIGA));
    spawn.push_back(pocketBiome(ClimateBiomeKind::POCKET_TUNDRA));
}

WorldChunkManagerPocket::~WorldChunkManagerPocket() = default;

BiomeGenBase* WorldChunkManagerPocket::loadedBiomeAt(int x, int z) const
{
    auto it = savedBiomeBlocks.find(ChunkCoordIntPair::chunkXZ2Int(x >> 4, z >> 4));
    if (it == savedBiomeBlocks.end())
    {
        return nullptr;
    }
    return it->second.biomes[static_cast<std::size_t>((x & 15) * 16 + (z & 15))];
}

BiomeGenBase* WorldChunkManagerPocket::getBiomeGenAt(int i, int j)
{
    if (BiomeGenBase* saved = loadedBiomeAt(i, j))
    {
        return saved;
    }
    return source.getBiome(i, j);
}

float WorldChunkManagerPocket::getRainfall(int i, int j)
{
    BiomeGenBase* biome = getBiomeGenAt(i, j);
    return biome != nullptr ? biome->rainfall : 0.5f;
}

float* WorldChunkManagerPocket::getRainfall(float* af, int i, int j, int k, int l)
{
    if (af == nullptr) af = new float[static_cast<std::size_t>(k) * static_cast<std::size_t>(l)];
    for (int x = 0; x < k; x++)
    {
        for (int z = 0; z < l; z++)
        {
            BiomeGenBase* biome = getBiomeGenAt(i + x, j + z);
            af[x + z * k] = biome != nullptr ? biome->rainfall : 0.5f;
        }
    }
    return af;
}

float WorldChunkManagerPocket::getTemperature(int i, int j, int k)
{
    (void)j;
    return source.getTemperatureBlock(i, k, 1, 1)[0];
}

float WorldChunkManagerPocket::getTemperatureAtHeight(float f, int i)
{
    (void)i;
    return f;
}

float* WorldChunkManagerPocket::initTemperatureCache(int i, int j, int k, int l)
{
    temperatureCache = getTemperatures(temperatureCache, i, j, k, l);
    return temperatureCache;
}

float* WorldChunkManagerPocket::getTemperatures(float* af, int i, int j, int k, int l)
{
    float* values = source.getTemperatureBlock(i, j, k, l);
    if (af == nullptr) af = new float[static_cast<std::size_t>(k) * static_cast<std::size_t>(l)];
    std::memcpy(af, values, sizeof(float) * static_cast<std::size_t>(k) * static_cast<std::size_t>(l));
    return af;
}

BiomeGenBase** WorldChunkManagerPocket::func_35557_b(BiomeGenBase** abiomegenbase, int i, int j, int k, int l)
{
    return getBiomeGenAt(abiomegenbase, i, j, k, l, false);
}

BiomeGenBase** WorldChunkManagerPocket::loadRendererData(int i, int j, int k, int l)
{
    return loadBlockGeneratorData(rendererBiomeGenCache, i, j, k, l);
}

BiomeGenBase** WorldChunkManagerPocket::loadBlockGeneratorData(BiomeGenBase** abiomegenbase, int i, int j, int k, int l)
{
    BiomeGenBase** values = source.getBiomeBlock(i, j, k, l);
    if (abiomegenbase == nullptr) abiomegenbase = new BiomeGenBase*[static_cast<std::size_t>(k) * static_cast<std::size_t>(l)];
    std::copy(values, values + static_cast<std::size_t>(k) * static_cast<std::size_t>(l), abiomegenbase);
    return abiomegenbase;
}

BiomeGenBase** WorldChunkManagerPocket::getBiomeGenAt(BiomeGenBase** abiomegenbase, int i, int j, int k, int l, bool flag)
{
    (void)flag;
    return loadBlockGeneratorData(abiomegenbase, i, j, k, l);
}

bool WorldChunkManagerPocket::areBiomesViable(int i, int j, int k, std::vector<BiomeGenBase*>& list)
{
    int minX = (i - k) >> 2;
    int minZ = (j - k) >> 2;
    int maxX = (i + k) >> 2;
    int maxZ = (j + k) >> 2;
    for (int x = minX; x <= maxX; x++)
    {
        for (int z = minZ; z <= maxZ; z++)
        {
            if (std::find(list.begin(), list.end(), getBiomeGenAt(x << 2, z << 2)) == list.end())
            {
                return false;
            }
        }
    }
    return true;
}

ChunkPosition* WorldChunkManagerPocket::func_35556_a(int i, int j, int k, std::vector<BiomeGenBase*>& list, RevisionEngine::util::Random& random)
{
    int minX = (i - k) >> 2;
    int minZ = (j - k) >> 2;
    int maxX = (i + k) >> 2;
    int maxZ = (j + k) >> 2;
    ChunkPosition* result = nullptr;
    int found = 0;
    for (int x = minX; x <= maxX; x++)
    {
        for (int z = minZ; z <= maxZ; z++)
        {
            if (std::find(list.begin(), list.end(), getBiomeGenAt(x << 2, z << 2)) != list.end() &&
                (result == nullptr || random.nextInt(found + 1) == 0))
            {
                result = new ChunkPosition(x << 2, 0, z << 2);
                found++;
            }
        }
    }
    return result;
}

void WorldChunkManagerPocket::cleanupCache()
{
}

void WorldChunkManagerPocket::setBiomeIds(int i, int j, const std::uint8_t* ids, int count)
{
    if (ids == nullptr) return;
    SavedBiomeBlock block;
    for (int index = 0; index < count && index < 256; index++)
    {
        int id = static_cast<int>(ids[index]) & 0xff;
        BiomeGenBase* biome = BiomeGenBase::biomeList[static_cast<std::size_t>(id)];
        if (biome != nullptr)
        {
            block.biomes[static_cast<std::size_t>(index)] = biome;
        }
    }
    // Do not shift them a second time here.
    savedBiomeBlocks[ChunkCoordIntPair::chunkXZ2Int(i, j)] = block;
}

void WorldChunkManagerPocket::getBiomeIds(int baseX, int baseZ, std::vector<std::uint8_t>& out)
{
    out.assign(256, 0);
    for (int x = 0; x < 16; x++)
    {
        for (int z = 0; z < 16; z++)
        {
            BiomeGenBase* biome = getBiomeGenAt(baseX + x, baseZ + z);
            out[static_cast<std::size_t>(x * 16 + z)] = biome != nullptr ? static_cast<std::uint8_t>(biome->biomeID) : 0;
        }
    }
}

ChunkProviderPocket::ChunkProviderPocket(World* world, std::int64_t seed, bool mapFeatures, PocketDimensionStyle style) : worldObj(world), dimensionStyle(style), mapFeaturesEnabled(mapFeatures), random(seed), lperlinNoise1(random, 16), lperlinNoise2(random, 16), perlinNoise1(random, 8), perlinNoise2(random, 4), perlinNoise3(random, 4), scaleNoise(random, 10), depthNoise(random, 16), forestNoise(random, 8)
{
    buffer.resize(1024);
    pnr.resize(425);
    ar.resize(425);
    br.resize(425);
    sr.resize(425);
    dr.resize(425);
    sandBuffer.resize(256);
    gravelBuffer.resize(256);
    depthBuffer.resize(256);
}

ChunkProviderPocket::~ChunkProviderPocket() = default;

float* ChunkProviderPocket::getEndHeights(float* out, int x, int y, int z, int width, int height, int depth)
{
    const float baseScale = 684.412f;
    const float horizontalScale = baseScale * 2.0f;
    const float verticalScale = baseScale;
    scaleNoise.getRegion(sr.data(), x, z, width, depth, 1.121f, 1.121f, 0.5f);
    depthNoise.getRegion(dr.data(), x, z, width, depth, 200.0f, 200.0f, 0.5f);
    perlinNoise1.getRegion(pnr.data(), static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), width, height, depth, horizontalScale / 80.0f, verticalScale / 160.0f, horizontalScale / 80.0f);
    lperlinNoise1.getRegion(ar.data(), static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), width, height, depth, horizontalScale, verticalScale, horizontalScale);
    lperlinNoise2.getRegion(br.data(), static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), width, height, depth, horizontalScale, verticalScale, horizontalScale);

    int p = 0;
    int pp = 0;
    for (int xx = 0; xx < width; xx++)
    {
        for (int zz = 0; zz < depth; zz++)
        {
            float columnScale = (sr[static_cast<std::size_t>(pp)] + 256.0f) / 512.0f;
            if (columnScale > 1.0f)
            {
                columnScale = 1.0f;
            }
            float columnDepth = dr[static_cast<std::size_t>(pp)] / 8000.0f;
            if (columnDepth < 0.0f)
            {
                columnDepth = -columnDepth * 0.3f;
            }
            columnDepth = columnDepth * 3.0f - 2.0f;
            const float xd = static_cast<float>(xx + x);
            const float zd = static_cast<float>(zz + z);
            float falloff = 100.0f - std::sqrt(xd * xd + zd * zd) * 8.0f;
            if (falloff > 80.0f) falloff = 80.0f;
            if (falloff < -100.0f) falloff = -100.0f;
            if (columnDepth > 1.0f) columnDepth = 1.0f;
            columnDepth /= 8.0f;
            columnDepth = 0.0f;
            if (columnScale < 0.0f) columnScale = 0.0f;
            columnScale += 0.5f;
            columnDepth = columnDepth * height / 16.0f;
            pp++;
            const float center = height / 2.0f;
            for (int yy = 0; yy < height; yy++)
            {
                float vertical = (yy - center) * 8.0f / columnScale;
                if (vertical < 0.0f) vertical = -vertical;
                const float low = ar[static_cast<std::size_t>(p)] / 512.0f;
                const float high = br[static_cast<std::size_t>(p)] / 512.0f;
                float blend = (pnr[static_cast<std::size_t>(p)] / 10.0f + 1.0f) / 2.0f;
                float value;
                if (blend < 0.0f) value = low;
                else if (blend > 1.0f) value = high;
                else value = low + (high - low) * blend;
                value -= 8.0f;
                value += falloff;
                if (yy > height / 2 - 2)
                {
                    float slide = (yy - (height / 2 - 2)) / 64.0f;
                    if (slide < 0.0f) slide = 0.0f;
                    if (slide > 1.0f) slide = 1.0f;
                    value = value * (1.0f - slide) - 3000.0f * slide;
                }
                if (yy < 8)
                {
                    float slide = (8 - yy) / 7.0f;
                    value = value * (1.0f - slide) - 30.0f * slide;
                }
                out[p++] = value;
            }
        }
    }
    return out;
}

void ChunkProviderPocket::prepareEndHeights(int chunkX, int chunkZ, std::uint8_t* blocks)
{
    const int xChunks = 4;
    const int xSize = xChunks + 1;
    const int ySize = POCKET_HEIGHT / 8 + 1;
    const int zSize = xChunks + 1;
    float* heights = getEndHeights(buffer.data(), chunkX * xChunks, 0, chunkZ * xChunks, xSize, ySize, zSize);

    for (int xc = 0; xc < xChunks; xc++)
    {
        for (int zc = 0; zc < xChunks; zc++)
        {
            for (int yc = 0; yc < POCKET_HEIGHT / 8; yc++)
            {
                const float yStep = 1.0f / 8.0f;
                float s0 = heights[((xc + 0) * zSize + (zc + 0)) * ySize + (yc + 0)];
                float s1 = heights[((xc + 0) * zSize + (zc + 1)) * ySize + (yc + 0)];
                float s2 = heights[((xc + 1) * zSize + (zc + 0)) * ySize + (yc + 0)];
                float s3 = heights[((xc + 1) * zSize + (zc + 1)) * ySize + (yc + 0)];
                const float s0a = (heights[((xc + 0) * zSize + (zc + 0)) * ySize + (yc + 1)] - s0) * yStep;
                const float s1a = (heights[((xc + 0) * zSize + (zc + 1)) * ySize + (yc + 1)] - s1) * yStep;
                const float s2a = (heights[((xc + 1) * zSize + (zc + 0)) * ySize + (yc + 1)] - s2) * yStep;
                const float s3a = (heights[((xc + 1) * zSize + (zc + 1)) * ySize + (yc + 1)] - s3) * yStep;
                for (int y = 0; y < 8; y++)
                {
                    const float xStep = 0.25f;
                    float v0 = s0;
                    float v1 = s1;
                    const float x0 = (s2 - s0) * xStep;
                    const float x1 = (s3 - s1) * xStep;
                    for (int x = 0; x < 4; x++)
                    {
                        int offset = (x + xc * 4) << worldObj->xShift | (zc * 4) << worldObj->heightShift | (yc * 8 + y);
                        const int stride = 1 << worldObj->heightShift;
                        float value = v0;
                        const float zDelta = (v1 - v0) * 0.25f;
                        for (int z = 0; z < 4; z++)
                        {
                            blocks[offset] = value > 0.0f ? static_cast<std::uint8_t>(Block::whiteStone->blockID) : 0;
                            offset += stride;
                            value += zDelta;
                        }
                        v0 += x0;
                        v1 += x1;
                    }
                    s0 += s0a;
                    s1 += s1a;
                    s2 += s2a;
                    s3 += s3a;
                }
            }
        }
    }
}

void ChunkProviderPocket::buildEndSurfaces(std::uint8_t* blocks)
{
    for (int i = 0; i < 16 * POCKET_HEIGHT * 16; i++)
    {
        if (blocks[i] == Block::stone->blockID)
        {
            blocks[i] = static_cast<std::uint8_t>(Block::whiteStone->blockID);
        }
    }
}

void ChunkProviderPocket::populateEnd(int chunkX, int chunkZ)
{
    if (BiomeGenBase::sky == nullptr || BiomeGenBase::sky->biomeDecorator == nullptr)
    {
        return;
    }
    BlockSand::fallInstantly = true;
    PocketRandom decoratorRandom(worldObj->getWorldSeed());
    decoratorRandom.setSeed(worldObj->getWorldSeed());
    const int xScale = (decoratorRandom.nextLong() / 2) * 2 + 1;
    const int zScale = (decoratorRandom.nextLong() / 2) * 2 + 1;
    decoratorRandom.setSeed((static_cast<std::int64_t>(chunkX) * xScale + static_cast<std::int64_t>(chunkZ) * zScale) ^ worldObj->getWorldSeed());
    BiomeEndDecorator* decorator = dynamic_cast<BiomeEndDecorator*>(BiomeGenBase::sky->biomeDecorator);
    if (decorator != nullptr)
    {
        decorator->decoratePocket(worldObj, decoratorRandom, chunkX * 16, chunkZ * 16);
    }
    BlockSand::fallInstantly = false;
}

float* ChunkProviderPocket::getNetherHeights(float* out, int x, int y, int z, int width, int height, int depth)
{
    const float scale = 684.412f;
    const float verticalScale = 2053.236f;
    scaleNoise.getRegion(sr.data(), x, z, width, depth, 1.0f, 1.0f, 0.5f);
    depthNoise.getRegion(dr.data(), x, z, width, depth, 100.0f, 100.0f, 0.5f);
    perlinNoise1.getRegion(pnr.data(), static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), width, height, depth, scale / 80.0f, verticalScale / 60.0f, scale / 80.0f);
    lperlinNoise1.getRegion(ar.data(), static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), width, height, depth, scale, verticalScale, scale);
    lperlinNoise2.getRegion(br.data(), static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), width, height, depth, scale, verticalScale, scale);

    std::vector<float> heightCurve(static_cast<std::size_t>(height));
    for (int i = 0; i < height; i++)
    {
        heightCurve[static_cast<std::size_t>(i)] = static_cast<float>(std::cos(static_cast<double>(i) * 3.1415926535897931 * 6.0 / static_cast<double>(height)) * 2.0);
        double edge = i;
        if (i > height / 2)
        {
            edge = height - 1 - i;
        }
        if (edge < 4.0)
        {
            edge = 4.0 - edge;
            heightCurve[static_cast<std::size_t>(i)] -= static_cast<float>(edge * edge * edge * 10.0);
        }
    }

    int outIndex = 0;
    int columnIndex = 0;
    for (int xx = 0; xx < width; xx++)
    {
        for (int zz = 0; zz < depth; zz++)
        {
            float columnScale = (sr[static_cast<std::size_t>(columnIndex)] + 256.0f) / 512.0f;
            if (columnScale > 1.0f)
            {
                columnScale = 1.0f;
            }
            float columnDepth = dr[static_cast<std::size_t>(columnIndex)] / 8000.0f;
            if (columnDepth < 0.0f)
            {
                columnDepth = -columnDepth;
            }
            columnDepth = columnDepth * 3.0f - 3.0f;
            if (columnDepth < 0.0f)
            {
                columnDepth /= 2.0f;
                if (columnDepth < -1.0f)
                {
                    columnDepth = -1.0f;
                }
                columnDepth /= 1.4f;
                columnDepth /= 2.0f;
                columnScale = 0.0f;
            }
            else
            {
                if (columnDepth > 1.0f)
                {
                    columnDepth = 1.0f;
                }
                columnDepth /= 6.0f;
            }
            columnScale += 0.5f;
            columnDepth = columnDepth * height / 16.0f;
            columnIndex++;
            for (int yy = 0; yy < height; yy++)
            {
                float value = 0.0f;
                const float vertical = heightCurve[static_cast<std::size_t>(yy)];
                const float low = ar[static_cast<std::size_t>(outIndex)] / 512.0f;
                const float high = br[static_cast<std::size_t>(outIndex)] / 512.0f;
                float blend = (pnr[static_cast<std::size_t>(outIndex)] / 10.0f + 1.0f) / 2.0f;
                if (blend < 0.0f)
                {
                    value = low;
                }
                else if (blend > 1.0f)
                {
                    value = high;
                }
                else
                {
                    value = low + (high - low) * blend;
                }
                value -= vertical;
                if (yy > height - 4)
                {
                    const float slide = static_cast<float>(yy - (height - 4)) / 3.0f;
                    value = value * (1.0f - slide) - 10.0f * slide;
                }
                if (static_cast<float>(yy) < 0.0f)
                {
                    const float slide = -static_cast<float>(yy) / 4.0f;
                    value = value * (1.0f - slide) - 10.0f * slide;
                }
                out[outIndex++] = value;
            }
        }
    }
    return out;
}

void ChunkProviderPocket::prepareNetherHeights(int chunkX, int chunkZ, std::uint8_t* blocks)
{
    const int xChunks = 4;
    const int xSize = xChunks + 1;
    const int ySize = POCKET_HEIGHT / 8 + 1;
    const int zSize = xChunks + 1;
    float* heights = getNetherHeights(buffer.data(), chunkX * xChunks, 0, chunkZ * xChunks, xSize, ySize, zSize);

    for (int xc = 0; xc < xChunks; xc++)
    {
        for (int zc = 0; zc < xChunks; zc++)
        {
            for (int yc = 0; yc < POCKET_HEIGHT / 8; yc++)
            {
                const float yStep = 1.0f / 8.0f;
                float s0 = heights[((xc + 0) * zSize + (zc + 0)) * ySize + (yc + 0)];
                float s1 = heights[((xc + 0) * zSize + (zc + 1)) * ySize + (yc + 0)];
                float s2 = heights[((xc + 1) * zSize + (zc + 0)) * ySize + (yc + 0)];
                float s3 = heights[((xc + 1) * zSize + (zc + 1)) * ySize + (yc + 0)];
                const float s0a = (heights[((xc + 0) * zSize + (zc + 0)) * ySize + (yc + 1)] - s0) * yStep;
                const float s1a = (heights[((xc + 0) * zSize + (zc + 1)) * ySize + (yc + 1)] - s1) * yStep;
                const float s2a = (heights[((xc + 1) * zSize + (zc + 0)) * ySize + (yc + 1)] - s2) * yStep;
                const float s3a = (heights[((xc + 1) * zSize + (zc + 1)) * ySize + (yc + 1)] - s3) * yStep;
                for (int y = 0; y < 8; y++)
                {
                    const float xStep = 0.25f;
                    float v0 = s0;
                    float v1 = s1;
                    const float x0 = (s2 - s0) * xStep;
                    const float x1 = (s3 - s1) * xStep;
                    for (int x = 0; x < 4; x++)
                    {
                        int offset = (x + xc * 4) << worldObj->xShift | (zc * 4) << worldObj->heightShift | (yc * 8 + y);
                        const int stride = 1 << worldObj->heightShift;
                        float value = v0;
                        const float zDelta = (v1 - v0) * 0.25f;
                        for (int z = 0; z < 4; z++)
                        {
                            int block = 0;
                            if (yc * 8 + y < 32)
                            {
                                block = Block::lavaStill->blockID;
                            }
                            if (value > 0.0f)
                            {
                                block = Block::netherrack->blockID;
                            }
                            blocks[offset] = static_cast<std::uint8_t>(block);
                            offset += stride;
                            value += zDelta;
                        }
                        v0 += x0;
                        v1 += x1;
                    }
                    s0 += s0a;
                    s1 += s1a;
                    s2 += s2a;
                    s3 += s3a;
                }
            }
        }
    }
}

void ChunkProviderPocket::buildNetherSurfaces(int chunkX, int chunkZ, std::uint8_t* blocks)
{
    const float scale = 1.0f / 32.0f;
    perlinNoise2.getRegion(sandBuffer.data(), chunkX * 16, chunkZ * 16, 16, 16, scale, scale, 1.0f);
    perlinNoise2.getRegion(gravelBuffer.data(), static_cast<float>(chunkX * 16), 109.0f, static_cast<float>(chunkZ * 16), 16, 1, 16, scale, 1.0f, scale);
    perlinNoise3.getRegion(depthBuffer.data(), chunkX * 16, chunkZ * 16, 16, 16, scale * 2.0f, scale * 2.0f, scale * 2.0f);

    const int sea = POCKET_HEIGHT - 64;
    for (int l = 0; l < 16; l++)
    {
        for (int i1 = 0; i1 < 16; i1++)
        {
            bool soulSand = sandBuffer[l + i1 * 16] + random.nextDouble() * 0.2 > 0.0;
            bool gravel = gravelBuffer[l + i1 * 16] + random.nextDouble() * 0.2 > 0.0;
            int runDepth = static_cast<int>(depthBuffer[l + i1 * 16] / 3.0f + 3.0f + random.nextDouble() * 0.25);
            int run = -1;
            std::int8_t top = static_cast<std::int8_t>(Block::netherrack->blockID);
            std::int8_t filler = static_cast<std::int8_t>(Block::netherrack->blockID);
            for (int y = POCKET_HEIGHT - 1; y >= 0; y--)
            {
                const int offset = (i1 * 16 + l) * POCKET_HEIGHT + y;
                if (y >= POCKET_HEIGHT - 1 - random.nextInt(5) ||
                    y <= random.nextInt(5))
                {
                    blocks[offset] = static_cast<std::uint8_t>(Block::bedrock->blockID);
                    continue;
                }
                const std::uint8_t old = blocks[offset];
                if (old == 0)
                {
                    run = -1;
                    continue;
                }
                if (old != static_cast<std::uint8_t>(Block::netherrack->blockID))
                {
                    continue;
                }
                if (run == -1)
                {
                    if (runDepth <= 0)
                    {
                        top = 0;
                        filler = static_cast<std::int8_t>(Block::netherrack->blockID);
                    }
                    else if (y >= sea - 4 && y <= sea + 1)
                    {
                        top = static_cast<std::int8_t>(Block::netherrack->blockID);
                        filler = static_cast<std::int8_t>(Block::netherrack->blockID);
                        if (gravel)
                        {
                            top = static_cast<std::int8_t>(Block::gravel->blockID);
                        }
                        if (soulSand)
                        {
                            top = static_cast<std::int8_t>(Block::slowSand->blockID);
                            filler = static_cast<std::int8_t>(Block::slowSand->blockID);
                        }
                    }
                    if (y < sea && top == 0)
                    {
                        top = static_cast<std::int8_t>(Block::lavaStill->blockID);
                    }
                    run = runDepth;
                    blocks[offset] = static_cast<std::uint8_t>(y >= sea - 1 ? top : filler);
                    continue;
                }
                if (run > 0)
                {
                    run--;
                    blocks[offset] = static_cast<std::uint8_t>(filler);
                }
            }
        }
    }
}

void ChunkProviderPocket::generateNetherCaves(int chunkX, int chunkZ, std::uint8_t* blocks)
{
    PocketHellCaves caves;
    caves.generate(worldObj, chunkX, chunkZ, blocks);
}

void ChunkProviderPocket::populateNether(int chunkX, int chunkZ)
{
    const int xo = chunkX * 16;
    const int zo = chunkZ * 16;
    random.setSeed(worldObj->getWorldSeed());
    const int xScale = (random.nextLong() / 2) * 2 + 1;
    const int zScale = (random.nextLong() / 2) * 2 + 1;
    random.setSeed((static_cast<std::int64_t>(chunkX) * xScale + static_cast<std::int64_t>(chunkZ) * zScale) ^ worldObj->getWorldSeed());

    auto placeLava = [&](int x, int y, int z)
    {
        if (y <= 0 || y >= POCKET_HEIGHT - 1) return;
        if (worldObj->getBlockId(x, y + 1, z) != Block::netherrack->blockID) return;
        const int current = worldObj->getBlockId(x, y, z);
        if (current != 0 && current != Block::netherrack->blockID) return;
        int stone = 0;
        int holes = 0;
        if (worldObj->getBlockId(x - 1, y, z) == Block::netherrack->blockID) stone++;
        if (worldObj->getBlockId(x + 1, y, z) == Block::netherrack->blockID) stone++;
        if (worldObj->getBlockId(x, y, z - 1) == Block::netherrack->blockID) stone++;
        if (worldObj->getBlockId(x, y, z + 1) == Block::netherrack->blockID) stone++;
        if (worldObj->getBlockId(x, y - 1, z) == Block::netherrack->blockID) stone++;
        if (worldObj->isAirBlock(x - 1, y, z)) holes++;
        if (worldObj->isAirBlock(x + 1, y, z)) holes++;
        if (worldObj->isAirBlock(x, y, z - 1)) holes++;
        if (worldObj->isAirBlock(x, y, z + 1)) holes++;
        if (worldObj->isAirBlock(x, y - 1, z)) holes++;
        if (stone == 1 && holes == 4)
        {
            worldObj->setBlockWithNotify(x, y, z, Block::lavaMoving->blockID);
        }
    };

    auto placeFire = [&](int x, int y, int z)
    {
        for (int n = 0; n < 64; n++)
        {
            const int bx = x + random.nextInt(8) - random.nextInt(8);
            const int by = y + random.nextInt(4) - random.nextInt(4);
            const int bz = z + random.nextInt(8) - random.nextInt(8);
            if (by > 0 && by < POCKET_HEIGHT - 1 && worldObj->isAirBlock(bx, by, bz) &&
                worldObj->getBlockId(bx, by - 1, bz) == Block::netherrack->blockID)
            {
                worldObj->setBlockWithNotify(bx, by, bz, Block::fire->blockID);
            }
        }
    };

    auto placeGlowstone = [&](int x, int y, int z)
    {
        if (y <= 0 || y >= POCKET_HEIGHT - 1) return;
        if (!worldObj->isAirBlock(x, y, z) ||
            worldObj->getBlockId(x, y + 1, z) != Block::netherrack->blockID)
        {
            return;
        }
        worldObj->setBlockWithNotify(x, y, z, Block::glowStone->blockID);
        for (int n = 0; n < 256; n++)
        {
            const int bx = x + random.nextInt(8) - random.nextInt(8);
            const int by = y - random.nextInt(12);
            const int bz = z + random.nextInt(8) - random.nextInt(8);
            if (by <= 0 || by >= POCKET_HEIGHT - 1 || !worldObj->isAirBlock(bx, by, bz))
            {
                continue;
            }
            int netherrack = 0;
            if (worldObj->getBlockId(bx - 1, by, bz) == Block::netherrack->blockID) netherrack++;
            if (worldObj->getBlockId(bx + 1, by, bz) == Block::netherrack->blockID) netherrack++;
            if (worldObj->getBlockId(bx, by - 1, bz) == Block::netherrack->blockID) netherrack++;
            if (worldObj->getBlockId(bx, by + 1, bz) == Block::netherrack->blockID) netherrack++;
            if (worldObj->getBlockId(bx, by, bz - 1) == Block::netherrack->blockID) netherrack++;
            if (worldObj->getBlockId(bx, by, bz + 1) == Block::netherrack->blockID) netherrack++;
            if (netherrack >= 1)
            {
                worldObj->setBlockWithNotify(bx, by, bz, Block::glowStone->blockID);
            }
        }
    };

    for (int n = 0; n < 8; n++)
    {
        placeLava(xo + random.nextInt(16) + 8, random.nextInt(POCKET_HEIGHT - 8) + 4, zo + random.nextInt(16) + 8);
    }

    int count = random.nextInt(random.nextInt(10) + 1) + 1;
    for (int n = 0; n < count; n++)
    {
        placeFire(xo + random.nextInt(16) + 8, random.nextInt(POCKET_HEIGHT - 8) + 4, zo + random.nextInt(16) + 8);
    }

    count = random.nextInt(random.nextInt(10) + 1);
    for (int n = 0; n < count; n++)
    {
        placeGlowstone(xo + random.nextInt(16) + 8, random.nextInt(POCKET_HEIGHT - 8) + 4, zo + random.nextInt(16) + 8);
    }

    for (int n = 0; n < 10; n++)
    {
        const int x = xo + random.nextInt(16) + 8;
        const int y = random.nextInt(POCKET_HEIGHT);
        const int z = zo + random.nextInt(16) + 8;
        if (y > 0 && y < POCKET_HEIGHT - 1 && worldObj->isAirBlock(x, y, z) &&
            worldObj->getBlockId(x, y - 1, z) == Block::netherrack->blockID)
        {
            placeGlowstone(x, y, z);
        }
    }

    if (random.nextInt(1) == 0)
    {
        const int x = xo + random.nextInt(16) + 8;
        const int y = random.nextInt(POCKET_HEIGHT);
        const int z = zo + random.nextInt(16) + 8;
        if (y > 0 && y < POCKET_HEIGHT - 1 && worldObj->isAirBlock(x, y, z) &&
            worldObj->getBlockId(x, y - 1, z) == Block::netherrack->blockID)
        {
            worldObj->setBlockWithNotify(x, y, z, Block::mushroomBrown->blockID);
        }
    }
    if (random.nextInt(1) == 0)
    {
        const int x = xo + random.nextInt(16) + 8;
        const int y = random.nextInt(POCKET_HEIGHT);
        const int z = zo + random.nextInt(16) + 8;
        if (y > 0 && y < POCKET_HEIGHT - 1 && worldObj->isAirBlock(x, y, z) &&
            worldObj->getBlockId(x, y - 1, z) == Block::netherrack->blockID)
        {
            worldObj->setBlockWithNotify(x, y, z, Block::mushroomRed->blockID);
        }
    }
}

void ChunkProviderPocket::prepareHeights(int chunkX, int chunkZ, std::uint8_t* blocks, const float* temperatures)
{
    (void)temperatures;
    const bool consoleFalloff = dimensionStyle == PocketDimensionStyle::OVERWORLD && worldObj->getWorldInfo()->getWorldSize() == EnumWorldSize::CONSOLE;
    const int worldMin = consoleFalloff ? worldObj->getWorldMinBlock() : 0;
    const int worldMax = consoleFalloff ? worldObj->getWorldMaxBlock() : 0;
    const int xChunks = 16 / 4;
    const int xSize = xChunks + 1;
    const int ySize = POCKET_HEIGHT / 8 + 1;
    const int zSize = xChunks + 1;
    float* heights = getHeights(buffer.data(), chunkX * xChunks, 0, chunkZ * xChunks, xSize, ySize, zSize);

    for (int xc = 0; xc < xChunks; xc++)
    {
        for (int zc = 0; zc < xChunks; zc++)
        {
            for (int yc = 0; yc < POCKET_HEIGHT / 8; yc++)
            {
                float yStep = 1.0f / 8.0f;
                float s0 = heights[((xc + 0) * zSize + (zc + 0)) * ySize + (yc + 0)];
                float s1 = heights[((xc + 0) * zSize + (zc + 1)) * ySize + (yc + 0)];
                float s2 = heights[((xc + 1) * zSize + (zc + 0)) * ySize + (yc + 0)];
                float s3 = heights[((xc + 1) * zSize + (zc + 1)) * ySize + (yc + 0)];
                float s0a = (heights[((xc + 0) * zSize + (zc + 0)) * ySize + (yc + 1)] - s0) * yStep;
                float s1a = (heights[((xc + 0) * zSize + (zc + 1)) * ySize + (yc + 1)] - s1) * yStep;
                float s2a = (heights[((xc + 1) * zSize + (zc + 0)) * ySize + (yc + 1)] - s2) * yStep;
                float s3a = (heights[((xc + 1) * zSize + (zc + 1)) * ySize + (yc + 1)] - s3) * yStep;
                for (int y = 0; y < 8; y++)
                {
                    float xStep = 1.0f / 4.0f;
                    float v0 = s0;
                    float v1 = s1;
                    float x0 = (s2 - s0) * xStep;
                    float x1 = (s3 - s1) * xStep;
                    for (int x = 0; x < 4; x++)
                    {
                        int offset = (x + xc * 4) << 11 | (zc * 4) << 7 | (yc * 8 + y);
                        const int stride = 1 << 7;
                        float zStep = 1.0f / 4.0f;
                        float value = v0;
                        float zDelta = (v1 - v0) * zStep;
                        for (int z = 0; z < 4; z++)
                        {
                            const int wx = chunkX * 16 + xc * 4 + x;
                            const int wz = chunkZ * 16 + zc * 4 + z;
                            const int blockY = yc * 8 + y;
                            float falloff = 0.0f;
                            bool edgeColumn = false;
                            if (consoleFalloff)
                            {
                                int edgeDistance = wx - worldMin;
                                if (worldMax - 1 - wx < edgeDistance) edgeDistance = worldMax - 1 - wx;
                                if (wz - worldMin < edgeDistance) edgeDistance = wz - worldMin;
                                if (worldMax - 1 - wz < edgeDistance) edgeDistance = worldMax - 1 - wz;
                                edgeColumn = edgeDistance == 0;
                                if (edgeDistance < 32)
                                {
                                    falloff = static_cast<float>(32 - edgeDistance) / 32.0f * 128.0f;
                                }
                            }

                            int block = 0;
                            if (blockY < POCKET_WATER_HEIGHT)
                            {
                                // The console edge is ocean, not a frozen wall.
                                block = falloff == 0.0f && worldObj->isPrecipitationColdAt(wx, POCKET_WATER_HEIGHT, wz) && blockY >= POCKET_WATER_HEIGHT - 1 ? Block::ice->blockID : Block::waterStill->blockID;
                            }
                            if (value > falloff) block = Block::stone->blockID;
                            if (edgeColumn)
                            {
                                if (blockY <= POCKET_WATER_HEIGHT - 10)
                                {
                                    block = Block::stone->blockID;
                                }
                                else if (blockY < POCKET_WATER_HEIGHT)
                                {
                                    block = Block::waterStill->blockID;
                                }
                            }
                            blocks[offset] = static_cast<std::uint8_t>(block);
                            offset += stride;
                            value += zDelta;
                        }
                        v0 += x0;
                        v1 += x1;
                    }
                    s0 += s0a;
                    s1 += s1a;
                    s2 += s2a;
                    s3 += s3a;
                }
            }
        }
    }
}

void ChunkProviderPocket::buildSurfaces(int chunkX, int chunkZ, std::uint8_t* blocks, BiomeGenBase** biomes)
{
    const float scale = 1.0f / 32.0f;
    perlinNoise2.getRegion(sandBuffer.data(), static_cast<float>(chunkX * 16), static_cast<float>(chunkZ * 16), 0.0f, 16, 16, 1, scale, scale, 1.0f);
    perlinNoise2.getRegion(gravelBuffer.data(), static_cast<float>(chunkX * 16), 109.01340f, static_cast<float>(chunkZ * 16), 16, 1, 16, scale, 1.0f, scale);
    perlinNoise3.getRegion(depthBuffer.data(), static_cast<float>(chunkX * 16), static_cast<float>(chunkZ * 16), 0.0f, 16, 16, 1, scale * 2.0f, scale * 2.0f, scale * 2.0f);
    for (int x = 0; x < 16; x++)
    {
        for (int z = 0; z < 16; z++)
        {
            float temperature = 1.0f;
            BiomeGenBase* biome = biomes[x + z * 16];
            bool sand = (sandBuffer[x + z * 16] + random.nextFloat() * 0.2f) > 0.0f;
            bool gravel = (gravelBuffer[x + z * 16] + random.nextFloat() * 0.2f) > 3.0f;
            int runDepth = static_cast<int>(depthBuffer[x + z * 16] / 3.0f + 3.0f + random.nextFloat() * 0.25f);
            int run = -1;
            int top = biome != nullptr ? biome->topBlock : Block::grass->blockID;
            int filler = biome != nullptr ? biome->fillerBlock : Block::dirt->blockID;
            for (int y = POCKET_HEIGHT - 1; y >= 0; y--)
            {
                int offset = (z * 16 + x) * POCKET_HEIGHT + y;
                if (y <= random.nextInt(5))
                {
                    blocks[offset] = static_cast<std::uint8_t>(Block::bedrock->blockID);
                }
                else
                {
                    int old = blocks[offset];
                    if (old == 0)
                    {
                        run = -1;
                    }
                    else if (old == Block::stone->blockID)
                    {
                        if (run == -1)
                        {
                            if (runDepth <= 0)
                            {
                                top = 0;
                                filler = Block::stone->blockID;
                            }
                            else if (y >= POCKET_WATER_HEIGHT - 4 && y <= POCKET_WATER_HEIGHT + 1)
                            {
                                top = biome != nullptr ? biome->topBlock : Block::grass->blockID;
                                filler = biome != nullptr ? biome->fillerBlock : Block::dirt->blockID;
                                if (gravel)
                                {
                                    top = 0;
                                    filler = Block::gravel->blockID;
                                }
                                if (sand)
                                {
                                    top = Block::sand->blockID;
                                    filler = Block::sand->blockID;
                                }
                            }
                            if (y < POCKET_WATER_HEIGHT && top == 0)
                            {
                                top = temperature < 0.15f ? Block::ice->blockID : Block::waterStill->blockID;
                            }
                            run = runDepth;
                            blocks[offset] = static_cast<std::uint8_t>(y >= POCKET_WATER_HEIGHT - 1 ? top : filler);
                        }
                        else if (run > 0)
                        {
                            run--;
                            blocks[offset] = static_cast<std::uint8_t>(filler);
                            if (run == 0 && filler == Block::sand->blockID)
                            {
                                run = random.nextInt(4);
                                filler = Block::sandStone->blockID;
                            }
                        }
                    }
                }
            }
        }
    }
}

float* ChunkProviderPocket::getHeights(float* out, int x, int y, int z, int width, int height, int depth)
{
    const float scale = 684.412f;
    PocketBiomeSource& source = static_cast<WorldChunkManagerPocket*>(worldObj->getWorldChunkManager())->source;
    scaleNoise.getRegion(sr.data(), x, z, width, depth, 1.121f, 1.121f, 0.5f);
    depthNoise.getRegion(dr.data(), x, z, width, depth, 200.0f, 200.0f, 0.5f);
    perlinNoise1.getRegion(pnr.data(), static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), width, height, depth, scale / 80.0f, scale / 160.0f, scale / 80.0f);
    lperlinNoise1.getRegion(ar.data(), static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), width, height, depth, scale, scale, scale);
    lperlinNoise2.getRegion(br.data(), static_cast<float>(x), static_cast<float>(y), static_cast<float>(z), width, height, depth, scale, scale, scale);

    int p = 0;
    int pp = 0;
    int wScale = 16 / width;
    for (int xx = 0; xx < width; xx++)
    {
        int xp = xx * wScale + wScale / 2;
        for (int zz = 0; zz < depth; zz++)
        {
            int zp = zz * wScale + wScale / 2;
            float temperature = source.temperatures[static_cast<std::size_t>(xp * 16 + zp)];
            float downfall = source.downfalls[static_cast<std::size_t>(xp * 16 + zp)] * temperature;
            float dryness = 1.0f - downfall;
            dryness *= dryness;
            dryness *= dryness;
            dryness = 1.0f - dryness;
            float scaleValue = ((sr[static_cast<std::size_t>(pp)] + 256.0f) / 512.0f);
            scaleValue *= dryness;
            if (scaleValue > 1.0f) scaleValue = 1.0f;
            float depthValue = dr[static_cast<std::size_t>(pp)] / 8000.0f;
            if (depthValue < 0.0f) depthValue = -depthValue * 0.3f;
            depthValue = depthValue * 3.0f - 2.0f;
            if (depthValue < 0.0f)
            {
                depthValue /= 2.0f;
                if (depthValue < -1.0f) depthValue = -1.0f;
                depthValue /= 1.4f;
                depthValue /= 2.0f;
                scaleValue = 0.0f;
            }
            else
            {
                if (depthValue > 1.0f) depthValue = 1.0f;
                depthValue /= 8.0f;
            }
            if (scaleValue < 0.0f) scaleValue = 0.0f;
            scaleValue += 0.5f;
            depthValue = depthValue * height / 16.0f;
            float center = height / 2.0f + depthValue * 4.0f;
            pp++;
            for (int yy = 0; yy < height; yy++)
            {
                float value = 0.0f;
                float vertical = (yy - center) * 12.0f / scaleValue;
                if (vertical < 0.0f) vertical *= 4.0f;
                float n1 = ar[static_cast<std::size_t>(p)] / 512.0f;
                float n2 = br[static_cast<std::size_t>(p)] / 512.0f;
                float blend = (pnr[static_cast<std::size_t>(p)] / 10.0f + 1.0f) / 2.0f;
                if (blend < 0.0f) value = n1;
                else if (blend > 1.0f) value = n2;
                else value = n1 + (n2 - n1) * blend;
                value -= vertical;
                if (yy > height - 4)
                {
                    float slide = (yy - (height - 4)) / (4 - 1.0f);
                    value = value * (1.0f - slide) + -10.0f * slide;
                }
                out[p] = value;
                p++;
            }
        }
    }
    return out;
}

int ChunkProviderPocket::topSolidBlock(int x, int z)
{
    int y = POCKET_HEIGHT - 1;
    while (y > 0)
    {
        int id = worldObj->getBlockId(x, y, z);
        Material* material = id == 0 ? Material::air : Block::blocksList[id]->blockMaterial;
        if (id != 0 && material != nullptr && material->getIsSolid() &&
            material != Material::leaves)
        {
            return y + 1;
        }
        y--;
    }
    return -1;
}

void ChunkProviderPocket::postProcess(int chunkX, int chunkZ)
{
    BlockSand::fallInstantly = true;
    const int xo = chunkX * 16;
    const int zo = chunkZ * 16;
    WorldChunkManagerPocket* manager = static_cast<WorldChunkManagerPocket*>(worldObj->getWorldChunkManager());
    PocketBiomeSource& source = manager->source;
    BiomeGenBase* biome = source.getBiome(xo + 16, zo + 16);

    random.setSeed(worldObj->getWorldSeed());
    int xScale = random.nextInt() / 2 * 2 + 1;
    int zScale = random.nextInt() / 2 * 2 + 1;
    std::int32_t mix = static_cast<std::int32_t>(static_cast<std::uint32_t>(chunkX) * static_cast<std::uint32_t>(xScale) + static_cast<std::uint32_t>(chunkZ) * static_cast<std::uint32_t>(zScale));
    random.setSeed(static_cast<std::int64_t>(mix) ^ worldObj->getWorldSeed());

    /*if (random.nextInt(4) == 0)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(128);
        int z = zo + random.nextInt(16) + 8;
        WorldGenLakes feature(Tile::calmWater->id);
        feature.place(level, &random, x, y, z);
    }*/
    /*if (random.nextInt(8) == 0)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(random.nextInt(120) + 8);
        int z = zo + random.nextInt(16) + 8;
        if (y < 64 || random.nextInt(10) == 0)
        {
            WorldGenLakes feature(Tile::calmLava->id);
            feature.place(level, &random, x, y, z);
        }
    }*/
    /*for (int i = 0; i < 8; i++)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(128);
        int z = zo + random.nextInt(16) + 8;
        WorldGenDungeons().place(level, random, x, y, z);
    }*/

    for (int i = 0; i < 10; i++)
    {
        int x = xo + random.nextInt(16);
        int y = random.nextInt(POCKET_HEIGHT);
        int z = zo + random.nextInt(16);
        placePocketClay(worldObj, random, 32, x, y, z);
    }
    for (int i = 0; i < 20; i++)
    {
        int x = xo + random.nextInt(16);
        int y = random.nextInt(POCKET_HEIGHT);
        int z = zo + random.nextInt(16);
        placePocketOre(worldObj, random, Block::dirt->blockID, 32, x, y, z);
    }
    for (int i = 0; i < 10; i++)
    {
        int x = xo + random.nextInt(16);
        int y = random.nextInt(POCKET_HEIGHT);
        int z = zo + random.nextInt(16);
        placePocketOre(worldObj, random, Block::gravel->blockID, 32, x, y, z);
    }
    for (int i = 0; i < 20; i++)
    {
        int x = xo + random.nextInt(16);
        int y = random.nextInt(POCKET_HEIGHT);
        int z = zo + random.nextInt(16);
        placePocketOre(worldObj, random, Block::oreCoal->blockID, 16, x, y, z);
    }
    for (int i = 0; i < 20; i++)
    {
        int x = xo + random.nextInt(16);
        int y = random.nextInt(64);
        int z = zo + random.nextInt(16);
        placePocketOre(worldObj, random, Block::oreIron->blockID, 8, x, y, z);
    }
    for (int i = 0; i < 2; i++)
    {
        int x = xo + random.nextInt(16);
        int y = random.nextInt(32);
        int z = zo + random.nextInt(16);
        placePocketOre(worldObj, random, Block::oreGold->blockID, 8, x, y, z);
    }
    for (int i = 0; i < 8; i++)
    {
        int x = xo + random.nextInt(16);
        int y = random.nextInt(16);
        int z = zo + random.nextInt(16);
        placePocketOre(worldObj, random, Block::oreRedstone->blockID, 7, x, y, z);
    }
    for (int i = 0; i < 1; i++)
    {
        int x = xo + random.nextInt(16);
        int y = random.nextInt(16);
        int z = zo + random.nextInt(16);
        placePocketOre(worldObj, random, Block::oreDiamond->blockID, 7, x, y, z);
    }
    for (int i = 0; i < 1; i++)
    {
        int x = xo + random.nextInt(16);
        int y = random.nextInt(16) + random.nextInt(16);
        int z = zo + random.nextInt(16);
        placePocketOre(worldObj, random, Block::oreLapis->blockID, 6, x, y, z);
    }

    int oFor = static_cast<int>((forestNoise.getValue(xo * 0.5f, zo * 0.5f) / 8.0f + random.nextFloat() * 4.0f + 4.0f) / 3.0f);
    int forests = 0;
    if (random.nextInt(10) == 0) forests += 1;
    ClimateBiomeKind kind = pocketKind(biome);
    if (kind == ClimateBiomeKind::POCKET_FOREST || kind == ClimateBiomeKind::POCKET_RAINFOREST)
    {
        forests += oFor + 2;
    }
    if (kind == ClimateBiomeKind::POCKET_SEASONAL_FOREST) forests += oFor + 1;
    if (kind == ClimateBiomeKind::POCKET_TAIGA) forests += oFor + 1;
    if (kind == ClimateBiomeKind::POCKET_DESERT || kind == ClimateBiomeKind::POCKET_TUNDRA || kind == ClimateBiomeKind::POCKET_PLAINS) forests -= 20;

    for (int i = 0; i < forests; i++)
    {
        int x = xo + random.nextInt(16) + 8;
        int z = zo + random.nextInt(16) + 8;
        int y = worldObj->getHeightValue(x, z);
        PocketTreeKind tree = pocketTreeForBiome(biome, random);
        placePocketTree(worldObj, random, static_cast<int>(tree), x, y, z);
    }

    for (int i = 0; i < 2; i++)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(POCKET_HEIGHT);
        int z = zo + random.nextInt(16) + 8;
        placePocketFlower(worldObj, random, Block::plantYellow->blockID, x, y, z);
    }
    if (random.nextInt(2) == 0)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(POCKET_HEIGHT);
        int z = zo + random.nextInt(16) + 8;
        placePocketFlower(worldObj, random, Block::plantRed->blockID, x, y, z);
    }
    if (random.nextInt(4) == 0)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(POCKET_HEIGHT);
        int z = zo + random.nextInt(16) + 8;
        placePocketFlower(worldObj, random, Block::mushroomBrown->blockID, x, y, z);
    }
    if (random.nextInt(8) == 0)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(POCKET_HEIGHT);
        int z = zo + random.nextInt(16) + 8;
        placePocketFlower(worldObj, random, Block::mushroomRed->blockID, x, y, z);
    }

    /*int grassCount = 1;
    for (int i = 0; i < grassCount; i++)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(Level::genDepth);
        int z = zo + random.nextInt(16) + 8;
        Feature* WorldGenTallGrass = biome->getWorldGenTallGrass(&random);
        if (WorldGenTallGrass)
        {
            WorldGenTallGrass->place(level, &random, x, y, z);
            delete WorldGenTallGrass;
        }
    }*/

    for (int i = 0; i < 10; i++)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(POCKET_HEIGHT);
        int z = zo + random.nextInt(16) + 8;
        placePocketReed(worldObj, random, x, y, z);
    }

    /*if (random.nextInt(32) == 0)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(128);
        int z = zo + random.nextInt(16) + 8;
        WorldGenPumpkin().place(level, random, x, y, z);
    }*/

    int cacti = kind == ClimateBiomeKind::POCKET_DESERT ? 5 : 0;
    for (int i = 0; i < cacti; i++)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(POCKET_HEIGHT);
        int z = zo + random.nextInt(16) + 8;
        placePocketCactus(worldObj, random, x, y, z);
    }

    for (int i = 0; i < 50; i++)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(random.nextInt(120) + 8);
        int z = zo + random.nextInt(16) + 8;
        placePocketSpring(worldObj, Block::waterMoving->blockID, x, y, z);
    }
    for (int i = 0; i < 20; i++)
    {
        int x = xo + random.nextInt(16) + 8;
        int y = random.nextInt(random.nextInt(random.nextInt(112) + 8) + 8);
        int z = zo + random.nextInt(16) + 8;
        placePocketSpring(worldObj, Block::lavaMoving->blockID, x, y, z);
    }

    // Pocket does not run a biome decorator; its active
    // surface pass is the snow check below.
    for (int x = xo + 8; x < xo + 8 + 16; x++)
    {
        for (int z = zo + 8; z < zo + 8 + 16; z++)
        {
            int y = topSolidBlock(x, z);
            if (worldObj->isPrecipitationColdAt(x, y, z) && y > 0 && y < POCKET_HEIGHT &&
                worldObj->isAirBlock(x, y, z) &&
                worldObj->getBlockMaterial(x, y - 1, z)->getIsSolid() &&
                worldObj->getBlockMaterial(x, y - 1, z) != Material::ice)
            {
                worldObj->setBlockWithNotify(x, y, z, Block::snow->blockID);
            }
        }
    }
    BlockSand::fallInstantly = false;
    (void)mapFeaturesEnabled;
}

bool ChunkProviderPocket::isEndIslandChunk(int chunkX, int chunkZ) const
{
    const int center = worldObj->getWorldCenterBlock();
    const int radius = worldObj->isFiniteWorld() ? std::min(112, worldObj->getWorldSizeBlocks() / 2 - 16) : 112;
    const int dx = chunkX * 16 + 8 - center;
    const int dz = chunkZ * 16 + 8 - center;
    const int limit = radius + 24;
    return dx * dx + dz * dz <= limit * limit;
}

Chunk* ChunkProviderPocket::createConsoleBorderChunk(int chunkX, int chunkZ)
{
    std::uint8_t* blocks = new std::uint8_t[16 * worldObj->worldHeight * 16]();
    const int sea = POCKET_WATER_HEIGHT;
    for (int x = 0; x < 16; x++)
    {
        for (int z = 0; z < 16; z++)
        {
            for (int y = 0; y < worldObj->worldHeight; y++)
            {
                const int offset = (x * 16 + z) * worldObj->worldHeight + y;
                if (y == 0 || y <= sea - 10)
                {
                    blocks[offset] = static_cast<std::uint8_t>(Block::stone->blockID);
                }
                else if (y < sea)
                {
                    blocks[offset] = static_cast<std::uint8_t>(Block::waterStill->blockID);
                }
            }
        }
    }
    Chunk* chunk = new Chunk(worldObj, blocks, chunkX, chunkZ);
    chunk->generateSkylightMap();
    chunk->neverSave = true;
    return chunk;
}

void ChunkProviderPocket::applyNetherTerrain(std::uint8_t* blocks)
{
    for (int x = 0; x < 16; x++)
    {
        for (int z = 0; z < 16; z++)
        {
            for (int y = 0; y < POCKET_HEIGHT; y++)
            {
                const int offset = (x * 16 + z) * POCKET_HEIGHT + y;
                const int id = blocks[offset];
                if (id == Block::waterStill->blockID || id == Block::waterMoving->blockID || id == Block::ice->blockID)
                {
                    blocks[offset] = static_cast<std::uint8_t>(Block::lavaStill->blockID);
                }
                else if (id != 0 && id != Block::bedrock->blockID && id != Block::obsidian->blockID && id != Block::lavaStill->blockID && id != Block::lavaMoving->blockID)
                {
                    blocks[offset] = static_cast<std::uint8_t>(Block::netherrack->blockID);
                }
            }
        }
    }
}

void ChunkProviderPocket::applyEndTerrain(int chunkX, int chunkZ, std::uint8_t* blocks)
{
    const int center = worldObj->getWorldCenterBlock();
    const int radius = worldObj->isFiniteWorld() ? std::min(112, worldObj->getWorldSizeBlocks() / 2 - 16) : 112;
    for (int x = 0; x < 16; x++)
    {
        for (int z = 0; z < 16; z++)
        {
            const int wx = chunkX * 16 + x;
            const int wz = chunkZ * 16 + z;
            const int dx = wx - center;
            const int dz = wz - center;
            const bool voidColumn = dx * dx + dz * dz > radius * radius;
            for (int y = 0; y < POCKET_HEIGHT; y++)
            {
                const int offset = (x * 16 + z) * POCKET_HEIGHT + y;
                if (voidColumn)
                {
                    blocks[offset] = 0;
                    continue;
                }
                const int id = blocks[offset];
                if (id == Block::waterStill->blockID || id == Block::waterMoving->blockID || id == Block::ice->blockID)
                {
                    blocks[offset] = 0;
                }
                else if (id != 0 && id != Block::bedrock->blockID && id != Block::obsidian->blockID && id != Block::whiteStone->blockID)
                {
                    blocks[offset] = static_cast<std::uint8_t>(Block::whiteStone->blockID);
                }
            }
        }
    }
}

Chunk* ChunkProviderPocket::provideChunk(int i, int j)
{
    if (dimensionStyle == PocketDimensionStyle::NETHER)
    {
        if (worldObj->isFiniteWorld() && !worldObj->isWithinWorldChunkBounds(i, j))
        {
            return new EmptyChunk(worldObj, i, j);
        }
        random.setSeed(static_cast<std::int64_t>(i) * 341873128712LL + static_cast<std::int64_t>(j) * 132897987541LL);
        std::uint8_t* blocks = new std::uint8_t[16 * POCKET_HEIGHT * 16]();
        prepareNetherHeights(i, j, blocks);
        buildNetherSurfaces(i, j, blocks);
        generateNetherCaves(i, j, blocks);
        Chunk* chunk = new Chunk(worldObj, blocks, i, j);
        chunk->generateSkylightMap();
        return chunk;
    }
    if (dimensionStyle == PocketDimensionStyle::END)
    {
        if (worldObj->isFiniteWorld() && !worldObj->isWithinWorldChunkBounds(i, j))
        {
            return new EmptyChunk(worldObj, i, j);
        }
        random.setSeed(static_cast<std::int64_t>(i) * 341873128712LL + static_cast<std::int64_t>(j) * 132897987541LL);
        std::uint8_t* blocks = new std::uint8_t[16 * POCKET_HEIGHT * 16]();
        prepareEndHeights(i, j, blocks);
        buildEndSurfaces(blocks);
        Chunk* chunk = new Chunk(worldObj, blocks, i, j);
        chunk->generateSkylightMap();
        return chunk;
    }
    if (worldObj->isFiniteWorld() && !worldObj->isWithinWorldChunkBounds(i, j))
    {
        if (worldObj->getWorldInfo()->getWorldSize() == EnumWorldSize::POCKET)
        {
            return new EmptyChunk(worldObj, i, j);
        }
        return createConsoleBorderChunk(i, j);
    }

    random.setSeed(static_cast<std::int64_t>(i) * 341872712LL + static_cast<std::int64_t>(j) * 132899541LL);
    std::uint8_t* blocks = new std::uint8_t[16 * POCKET_HEIGHT * 16]();
    Chunk* chunk = new Chunk(worldObj, blocks, i, j);
    WorldChunkManagerPocket* manager = static_cast<WorldChunkManagerPocket*>(worldObj->getWorldChunkManager());
    PocketBiomeSource& source = manager->source;
    BiomeGenBase** biomes = source.getBiomeBlock(i * 16, j * 16, 16, 16);
    prepareHeights(i, j, blocks, source.temperatures.data());
    buildSurfaces(i, j, blocks, biomes);

    // caveGenerator->generate(this, worldObj, i, j, blocks);
    // Canyon feature is not present in this revision.
    chunk->generateSkylightMap();
    return chunk;
}

void ChunkProviderPocket::populate(IChunkProvider* ichunkprovider, int i, int j)
{
    (void)ichunkprovider;
    if (dimensionStyle == PocketDimensionStyle::NETHER)
    {
        if (worldObj->isFiniteWorld() && !worldObj->isWithinWorldChunkBounds(i, j))
        {
            return;
        }
        populateNether(i, j);
        return;
    }
    if (dimensionStyle == PocketDimensionStyle::END)
    {
        if (worldObj->isFiniteWorld() && !worldObj->isWithinWorldChunkBounds(i, j))
        {
            return;
        }
        populateEnd(i, j);
        return;
    }
    if (worldObj->isFiniteWorld() && !worldObj->isWithinWorldChunkBounds(i, j))
    {
        return;
    }
    postProcess(i, j);
}

Chunk* ChunkProviderPocket::loadChunk(int i, int j)
{
    return provideChunk(i, j);
}

bool ChunkProviderPocket::chunkExists(int i, int j)
{
    (void)i;
    (void)j;
    return true;
}

bool ChunkProviderPocket::saveChunks(bool flag, IProgressUpdate* iprogressupdate)
{
    (void)flag;
    (void)iprogressupdate;
    return true;
}

bool ChunkProviderPocket::unload100OldestChunks()
{
    return false;
}

bool ChunkProviderPocket::canSave()
{
    return true;
}

std::string ChunkProviderPocket::makeString()
{
    return "RandomLevelSource";
}

std::vector<SpawnListEntry*>* ChunkProviderPocket::func_40377_a(EnumCreatureType* type, int i, int j, int k)
{
    (void)j;
    WorldChunkManager* manager = worldObj->getWorldChunkManager();
    BiomeGenBase* biome = manager != nullptr ? manager->getBiomeGenAtChunkCoord(new ChunkCoordIntPair(i >> 4, k >> 4)) : nullptr;
    return biome != nullptr ? &biome->getSpawnableList(type) : nullptr;
}

ChunkPosition* ChunkProviderPocket::func_40376_a(World* world, const std::string& s, int i, int j, int k)
{
    (void)world;
    (void)s;
    (void)i;
    (void)j;
    (void)k;
    return nullptr;
}

} // namespace RevisionEngine
