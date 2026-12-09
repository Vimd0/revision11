#include "world/level/levelgen/WorldGenBeta.h"

#include "world/level/levelgen/feature/WorldGenHouse.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockDeadBush.h"
#include "world/level/block/BlockFlower.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/block/BlockSand.h"
#include "world/level/block/BlockTallGrass.h"
#include "world/level/material/Material.h"
#include "world/entity/EnumCreatureType.h"
#include "world/level/ColorizerFoliage.h"
#include "world/level/ColorizerGrass.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "world/level/biome/BiomeGenBase.h"
#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/EmptyChunk.h"
#include "world/level/EnumWorldSize.h"
#include "world/level/EnumWorldType.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/level/IBlockAccess.h"
#include "world/level/levelgen/MapGenBase.h"
#include "world/level/levelgen/NoiseGeneratorOctaves.h"
#include "world/entity/SpawnListEntry.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"
#include "world/level/levelgen/feature/WorldGenBigTree.h"
#include "world/level/levelgen/feature/WorldGenCactus.h"
#include "world/level/levelgen/feature/WorldGenClay.h"
#include "world/level/levelgen/feature/WorldGenDeadBush.h"
#include "world/level/levelgen/feature/WorldGenDungeons.h"
#include "world/level/levelgen/feature/WorldGenFlowers.h"
#include "world/level/levelgen/feature/WorldGenForest.h"
#include "world/level/levelgen/feature/WorldGenLakes.h"
#include "world/level/levelgen/feature/WorldGenLiquids.h"
#include "world/level/levelgen/feature/WorldGenMinable.h"
#include "world/level/levelgen/feature/WorldGenPumpkin.h"
#include "world/level/levelgen/feature/WorldGenReed.h"
#include "world/level/levelgen/feature/WorldGenTaiga1.h"
#include "world/level/levelgen/feature/WorldGenTaiga2.h"
#include "world/level/levelgen/feature/WorldGenTallGrass.h"
#include "world/level/levelgen/feature/WorldGenTrees.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <vector>

namespace RevisionEngine
{

namespace
{

constexpr int BETA_HEIGHT = 128;
constexpr int BETA_SEA_LEVEL = 64;

const int betaGradients[12][3] = {
    {1, 1, 0}, {-1, 1, 0}, {1, -1, 0}, {-1, -1, 0},
    {1, 0, 1}, {-1, 0, 1}, {1, 0, -1}, {-1, 0, -1},
    {0, 1, 1}, {0, -1, 1}, {0, 1, -1}, {0, -1, -1}};

std::array<ClimateBiome*, 11> betaBiomes{};
std::array<BiomeGenBase*, 4096> betaBiomeLookup{};
bool betaBiomesInitialized = false;

ClimateBiome* makeBeta(ClimateBiomeKind kind, int id, const char* name, int colour, int leafColour, int top, int filler, float temperature, float rainfall)
{
    return new ClimateBiome(id, kind, name, colour, leafColour, top, filler, temperature, rainfall);
}

BiomeGenBase* betaBiome(ClimateBiomeKind kind)
{
    return betaBiomes[static_cast<std::size_t>(kind)];
}

void addBetaSpawn(std::vector<SpawnListEntry*>& list, const char* name, int weight, int min, int max)
{
    list.push_back(new SpawnListEntry(name, weight, min, max));
}

void configureBetaSpawns(BiomeGenBase* biome)
{
    biome->spawnableMonsterList.clear();
    biome->spawnableCreatureList.clear();
    biome->spawnableWaterCreatureList.clear();
    biome->spawnableCaveCreatureList.clear();

    addBetaSpawn(biome->spawnableMonsterList, "Spider", 10, 4, 4);
    addBetaSpawn(biome->spawnableMonsterList, "Zombie", 10, 4, 4);
    addBetaSpawn(biome->spawnableMonsterList, "Skeleton", 10, 4, 4);
    addBetaSpawn(biome->spawnableMonsterList, "Creeper", 10, 4, 4);
    addBetaSpawn(biome->spawnableMonsterList, "Slime", 10, 4, 4);
    // Default-world mobs remain eligible in the Beta feature as well.
    addBetaSpawn(biome->spawnableMonsterList, "Enderman", 1, 1, 4);

    addBetaSpawn(biome->spawnableCreatureList, "Sheep", 12, 4, 4);
    addBetaSpawn(biome->spawnableCreatureList, "Pig", 10, 4, 4);
    addBetaSpawn(biome->spawnableCreatureList, "Chicken", 10, 4, 4);
    addBetaSpawn(biome->spawnableCreatureList, "Cow", 8, 4, 4);
    addBetaSpawn(biome->spawnableWaterCreatureList, "Squid", 10, 4, 4);
}

BiomeGenBase* betaClimateBiome(double temperature, double humidity)
{
    int x = static_cast<int>(temperature * 63.0);
    int z = static_cast<int>(humidity * 63.0);
    if (x < 0) x = 0;
    if (z < 0) z = 0;
    if (x > 63) x = 63;
    if (z > 63) z = 63;
    BiomeGenBase* biome = betaBiomeLookup[static_cast<std::size_t>(x + z * 64)];
    return biome != nullptr ? biome : betaBiomes[0];
}

class MapGenCavesBeta : public MapGenBase
{
public:
    void generateLargeCaveNode(int i, int j, std::uint8_t* blocks, double x, double y, double z)
    {
        generateCaveNode(i, j, blocks, x, y, z, 1.0f + rand.nextFloat() * 6.0f, 0.0f, 0.0f, -1, -1, 0.5);
    }

    void generateCaveNode(int i, int j, std::uint8_t* blocks, double x, double y, double z, float radius, float yaw, float pitch, int start, int end, double verticalScale)
    {
        const double centerX = static_cast<double>(i * 16 + 8);
        const double centerZ = static_cast<double>(j * 16 + 8);
        float yawChange = 0.0f;
        float pitchChange = 0.0f;
        RevisionEngine::util::Random random(rand.nextLong());
        if (end <= 0)
        {
            int limit = range * 16 - 16;
            end = limit - random.nextInt(limit / 4);
        }

        bool topLevel = false;
        if (start == -1)
        {
            start = end / 2;
            topLevel = true;
        }

        int split = random.nextInt(end / 2) + end / 4;
        bool steep = random.nextInt(6) == 0;

        for (; start < end; start++)
        {
            double horizontal = 1.5 + std::sin(static_cast<float>(start) * 3.141593f / static_cast<float>(end)) * radius;
            double vertical = horizontal * verticalScale;
            float cosPitch = RevisionEngine::util::MathHelper::cos(pitch);
            float sinPitch = RevisionEngine::util::MathHelper::sin(pitch);
            x += RevisionEngine::util::MathHelper::cos(yaw) * cosPitch;
            y += sinPitch;
            z += RevisionEngine::util::MathHelper::sin(yaw) * cosPitch;

            if (steep)
            {
                pitch *= 0.92f;
            }
            else
            {
                pitch *= 0.7f;
            }

            pitch += pitchChange * 0.1f;
            yaw += yawChange * 0.1f;
            pitchChange *= 0.9f;
            yawChange *= 0.75f;
            pitchChange += (random.nextFloat() - random.nextFloat()) * random.nextFloat() * 2.0f;
            yawChange += (random.nextFloat() - random.nextFloat()) * random.nextFloat() * 4.0f;

            if (!topLevel && start == split && radius > 1.0f)
            {
                generateCaveNode(i, j, blocks, x, y, z, random.nextFloat() * 0.5f + 0.5f, yaw - 1.570796f, pitch / 3.0f, start, end, 1.0);
                generateCaveNode(i, j, blocks, x, y, z, random.nextFloat() * 0.5f + 0.5f, yaw + 1.570796f, pitch / 3.0f, start, end, 1.0);
                return;
            }

            if (!topLevel && random.nextInt(4) == 0)
            {
                continue;
            }

            double dx = x - centerX;
            double dz = z - centerZ;
            double remaining = static_cast<double>(end - start);
            double reach = radius + 2.0f + 16.0f;
            if ((dx * dx + dz * dz) - remaining * remaining > reach * reach)
            {
                return;
            }
            if (x < centerX - 16.0 - horizontal * 2.0 || z < centerZ - 16.0 - horizontal * 2.0 || x > centerX + 16.0 + horizontal * 2.0 || z > centerZ + 16.0 + horizontal * 2.0)
            {
                continue;
            }

            int minX = RevisionEngine::util::MathHelper::floor_double(x - horizontal) - i * 16 - 1;
            int maxX = (RevisionEngine::util::MathHelper::floor_double(x + horizontal) - i * 16) + 1;
            int minY = RevisionEngine::util::MathHelper::floor_double(y - vertical) - 1;
            int maxY = RevisionEngine::util::MathHelper::floor_double(y + vertical) + 1;
            int minZ = RevisionEngine::util::MathHelper::floor_double(z - horizontal) - j * 16 - 1;
            int maxZ = (RevisionEngine::util::MathHelper::floor_double(z + horizontal) - j * 16) + 1;

            if (minX < 0) minX = 0;
            if (maxX > 16) maxX = 16;
            if (minY < 1) minY = 1;
            if (maxY > 120) maxY = 120;
            if (minZ < 0) minZ = 0;
            if (maxZ > 16) maxZ = 16;

            bool hitWater = false;
            for (int bx = minX; !hitWater && bx < maxX; bx++)
            {
                for (int bz = minZ; !hitWater && bz < maxZ; bz++)
                {
                    for (int by = maxY + 1; !hitWater && by >= minY - 1; by--)
                    {
                        int index = (bx * 16 + bz) * BETA_HEIGHT + by;
                        if (by < 0 || by >= BETA_HEIGHT)
                        {
                            continue;
                        }
                        int block = blocks[index];
                        if (block == Block::waterMoving->blockID ||
                            block == Block::waterStill->blockID)
                        {
                            hitWater = true;
                        }
                        if (by != minY - 1 && bx != minX && bx != maxX - 1 &&
                            bz != minZ && bz != maxZ - 1)
                        {
                            by = minY;
                        }
                    }
                }
            }
            if (hitWater)
            {
                continue;
            }

            for (int bx = minX; bx < maxX; bx++)
            {
                double nx = (static_cast<double>(bx + i * 16) + 0.5 - x) / horizontal;
                for (int bz = minZ; bz < maxZ; bz++)
                {
                    double nz = (static_cast<double>(bz + j * 16) + 0.5 - z) / horizontal;
                    int index = (bx * 16 + bz) * BETA_HEIGHT + maxY;
                    bool carvedGrass = false;
                    if (nx * nx + nz * nz >= 1.0)
                    {
                        continue;
                    }
                    for (int by = maxY - 1; by >= minY; by--, index--)
                    {
                        double ny = (static_cast<double>(by) + 0.5 - y) / vertical;
                        if (ny > -0.7 && nx * nx + ny * ny + nz * nz < 1.0)
                        {
                            int old = blocks[index];
                            if (old == Block::grass->blockID)
                            {
                                carvedGrass = true;
                            }
                            if (old == Block::stone->blockID || old == Block::dirt->blockID || old == Block::grass->blockID)
                            {
                                if (by < 10)
                                {
                                    blocks[index] = static_cast<std::uint8_t>(Block::lavaMoving->blockID);
                                }
                                else
                                {
                                    blocks[index] = 0;
                                    if (carvedGrass && index > 0 &&
                                        blocks[index - 1] == Block::dirt->blockID)
                                    {
                                        blocks[index - 1] = static_cast<std::uint8_t>(Block::grass->blockID);
                                    }
                                }
                            }
                        }
                    }
                }
            }

            if (topLevel)
            {
                break;
            }
        }
    }

protected:
    void recursiveGenerate(World* world, int chunkX, int chunkZ, int originX, int originZ, std::uint8_t* blocks) override
    {
        (void)world;
        int attempts = rand.nextInt(rand.nextInt(rand.nextInt(40) + 1) + 1);
        if (rand.nextInt(15) != 0)
        {
            attempts = 0;
        }

        for (int i = 0; i < attempts; i++)
        {
            double x = chunkX * 16 + rand.nextInt(16);
            double y = rand.nextInt(rand.nextInt(120) + 8);
            double z = chunkZ * 16 + rand.nextInt(16);
            int count = 1;
            if (rand.nextInt(4) == 0)
            {
                generateLargeCaveNode(originX, originZ, blocks, x, y, z);
                count += rand.nextInt(4);
            }

            for (int j = 0; j < count; j++)
            {
                float yaw = rand.nextFloat() * 3.141593f * 2.0f;
                float pitch = ((rand.nextFloat() - 0.5f) * 2.0f) / 8.0f;
                float radius = rand.nextFloat() * 2.0f + rand.nextFloat();
                generateCaveNode(originX, originZ, blocks, x, y, z, radius, yaw, pitch, 0, 0, 1.0);
            }
        }
    }
};

} // namespace

void initializeBetaBiomes()
{
    if (betaBiomesInitialized)
    {
        return;
    }
    betaBiomesInitialized = true;
    betaBiomes[0] = makeBeta(ClimateBiomeKind::BETA_RAINFOREST, 128, "Beta Rainforest", 0x08fa36, 0x1ff458, Block::grass->blockID, Block::dirt->blockID, 0.95f, 0.9f);
    betaBiomes[1] = makeBeta(ClimateBiomeKind::BETA_SWAMPLAND, 129, "Beta Swampland", 0x07f9b2, 0x8baf48, Block::grass->blockID, Block::dirt->blockID, 0.8f, 0.9f);
    betaBiomes[2] = makeBeta(ClimateBiomeKind::BETA_SEASONAL_FOREST, 130, "Beta Seasonal Forest", 0x9be023, 0x4ee031, Block::grass->blockID, Block::dirt->blockID, 0.7f, 0.7f);
    betaBiomes[3] = makeBeta(ClimateBiomeKind::BETA_FOREST, 131, "Beta Forest", 0x056621, 0x4eba31, Block::grass->blockID, Block::dirt->blockID, 0.7f, 0.8f);
    betaBiomes[4] = makeBeta(ClimateBiomeKind::BETA_SAVANNA, 132, "Beta Savanna", 0xd9e023, 0x4ee031, Block::grass->blockID, Block::dirt->blockID, 0.6f, 0.2f);
    betaBiomes[5] = makeBeta(ClimateBiomeKind::BETA_SHRUBLAND, 133, "Beta Shrubland", 0xa1ad20, 0x4ee031, Block::grass->blockID, Block::dirt->blockID, 0.6f, 0.4f);
    betaBiomes[6] = makeBeta(ClimateBiomeKind::BETA_TAIGA, 134, "Beta Taiga", 0x2eb153, 0x7bb731, Block::grass->blockID, Block::dirt->blockID, 0.3f, 0.8f);
    betaBiomes[7] = makeBeta(ClimateBiomeKind::BETA_DESERT, 135, "Beta Desert", 0xfa9418, 0xc4d339, Block::sand->blockID, Block::sand->blockID, 0.95f, 0.1f);
    betaBiomes[8] = makeBeta(ClimateBiomeKind::BETA_PLAINS, 136, "Beta Plains", 0xffd910, 0x4ee031, Block::grass->blockID, Block::dirt->blockID, 0.8f, 0.4f);
    betaBiomes[9] = makeBeta(ClimateBiomeKind::BETA_ICE_DESERT, 137, "Beta Ice Desert", 0xffed93, 0xc4d339, Block::sand->blockID, Block::sand->blockID, 0.1f, 0.1f);
    betaBiomes[10] = makeBeta(ClimateBiomeKind::BETA_TUNDRA, 138, "Beta Tundra", 0x57ebf9, 0xc4d339, Block::grass->blockID, Block::dirt->blockID, 0.1f, 0.3f);

    for (ClimateBiome* biome : betaBiomes)
    {
        configureBetaSpawns(biome);
    }
    // b1.7.3 adds wolves to forest and taiga in their constructors.
    addBetaSpawn(betaBiomes[3]->spawnableCreatureList, "Wolf", 2, 4, 4);
    addBetaSpawn(betaBiomes[6]->spawnableCreatureList, "Wolf", 2, 4, 4);

    for (int temperature = 0; temperature < 64; temperature++)
    {
        for (int humidity = 0; humidity < 64; humidity++)
        {
            double t = static_cast<double>(temperature) / 63.0;
            double h = static_cast<double>(humidity) / 63.0;
            double combined = h * t;
            BiomeGenBase* biome = betaBiomes[10];
            if (t < 0.1)
            {
                biome = betaBiomes[10];
            }
            else if (combined < 0.2)
            {
                if (t < 0.5)
                {
                    biome = betaBiomes[10];
                }
                else if (t < 0.95)
                {
                    biome = betaBiomes[4];
                }
                else
                {
                    biome = betaBiomes[7];
                }
            }
            else if (combined > 0.5 && t < 0.7)
            {
                biome = betaBiomes[1];
            }
            else if (t < 0.5)
            {
                biome = betaBiomes[6];
            }
            else if (t < 0.97)
            {
                biome = combined < 0.35 ? betaBiomes[5] : betaBiomes[3];
            }
            else if (combined < 0.45)
            {
                biome = betaBiomes[8];
            }
            else if (combined < 0.9)
            {
                biome = betaBiomes[2];
            }
            else
            {
                biome = betaBiomes[0];
            }
            betaBiomeLookup[static_cast<std::size_t>(temperature + humidity * 64)] = biome;
        }
    }
}

int ClimateBiome::getGrassColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k)
{
    if (kind <= ClimateBiomeKind::BETA_TUNDRA)
    {
        if (auto* manager = dynamic_cast<WorldChunkManagerBeta*>(iblockaccess->getWorldChunkManager()))
        {
            double temp = 0.0;
            double hum = 0.0;
            manager->getClimateAt(i, k, temp, hum);
            return RevisionEngine::util::ColorizerGrass::getGrassColor(temp, hum);
        }
    }
    return BiomeGenBase::getGrassColorAtCoords(iblockaccess, i, j, k);
}

int ClimateBiome::getFoliageColorAtCoords(IBlockAccess* iblockaccess, int i, int j, int k)
{
    if (kind <= ClimateBiomeKind::BETA_TUNDRA)
    {
        if (auto* manager = dynamic_cast<WorldChunkManagerBeta*>(iblockaccess->getWorldChunkManager()))
        {
            double temp = 0.0;
            double hum = 0.0;
            manager->getClimateAt(i, k, temp, hum);
            return RevisionEngine::util::ColorizerFoliage::getFoliageColor(temp, hum);
        }
    }
    return BiomeGenBase::getFoliageColorAtCoords(iblockaccess, i, j, k);
}

BetaNoise2::BetaNoise2(RevisionEngine::util::Random& random) : originX(random.nextDouble() * 256.0), originY(random.nextDouble() * 256.0), originZ(random.nextDouble() * 256.0)
{
    for (int i = 0; i < 256; i++)
    {
        permutations[i] = i;
    }
    for (int i = 0; i < 256; i++)
    {
        int j = random.nextInt(256 - i) + i;
        std::swap(permutations[i], permutations[j]);
        permutations[i + 256] = permutations[i];
    }
}

int BetaNoise2::wrap(double d)
{
    return d <= 0.0 ? static_cast<int>(d) - 1 : static_cast<int>(d);
}

double BetaNoise2::grad(const int* table, double x, double z)
{
    return static_cast<double>(table[0]) * x + static_cast<double>(table[1]) * z;
}

void BetaNoise2::add(double* out, double x, double z, int width, int height, double scaleX, double scaleZ, double amplitude)
{
    static const double skew = 0.5 * (std::sqrt(3.0) - 1.0);
    static const double unskew = (3.0 - std::sqrt(3.0)) / 6.0;
    int index = 0;
    for (int ix = 0; ix < width; ix++)
    {
        double px = (x + ix) * scaleX + originX;
        for (int iz = 0; iz < height; iz++)
        {
            double pz = (z + iz) * scaleZ + originY;
            double skewOffset = (px + pz) * skew;
            int gridX = wrap(px + skewOffset);
            int gridZ = wrap(pz + skewOffset);
            double gridOffset = static_cast<double>(gridX + gridZ) * unskew;
            double x0 = static_cast<double>(gridX) - gridOffset;
            double z0 = static_cast<double>(gridZ) - gridOffset;
            double dx = px - x0;
            double dz = pz - z0;
            int nextX = dx > dz ? 1 : 0;
            int nextZ = dx > dz ? 0 : 1;
            double middleX = (dx - nextX) + unskew;
            double middleZ = (dz - nextZ) + unskew;
            double lastX = (dx - 1.0) + 2.0 * unskew;
            double lastZ = (dz - 1.0) + 2.0 * unskew;
            int pi0 = gridX & 0xff;
            int pj0 = gridZ & 0xff;
            int g0 = permutations[pi0 + permutations[pj0]] % 12;
            int g1 = permutations[pi0 + nextX + permutations[pj0 + nextZ]] % 12;
            int g2 = permutations[pi0 + 1 + permutations[pj0 + 1]] % 12;
            double n0 = 0.5 - dx * dx - dz * dz;
            double n1 = 0.5 - middleX * middleX - middleZ * middleZ;
            double n2 = 0.5 - lastX * lastX - lastZ * lastZ;
            double v0 = n0 < 0.0 ? 0.0 : (n0 *= n0, n0 * n0 * grad(betaGradients[g0], dx, dz));
            double v1 = n1 < 0.0 ? 0.0 : (n1 *= n1, n1 * n1 * grad(betaGradients[g1], middleX, middleZ));
            double v2 = n2 < 0.0 ? 0.0 : (n2 *= n2, n2 * n2 * grad(betaGradients[g2], lastX, lastZ));
            out[index++] += 70.0 * (v0 + v1 + v2) * amplitude;
        }
    }
}

BetaNoiseOctaves2::BetaNoiseOctaves2(RevisionEngine::util::Random& random, int count) : octaves(count)
{
    generators.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; i++)
    {
        generators.emplace_back(random);
    }
}

double* BetaNoiseOctaves2::getTemperatures(double* out, double x, double z, int width, int height, double scaleX, double scaleZ, double amplitude)
{
    scaleX /= 1.5;
    scaleZ /= 1.5;
    if (out == nullptr)
    {
        out = new double[static_cast<std::size_t>(width) * static_cast<std::size_t>(height)];
    }
    std::fill(out, out + static_cast<std::size_t>(width) * static_cast<std::size_t>(height), 0.0);
    double frequency = 1.0;
    double falloff = 1.0;
    for (int i = 0; i < octaves; i++)
    {
        generators[static_cast<std::size_t>(i)].add(out, x, z, width, height, scaleX * falloff, scaleZ * falloff, 0.55 / frequency);
        falloff *= amplitude;
        frequency *= 0.5;
    }
    return out;
}

WorldChunkManagerBeta::WorldChunkManagerBeta(World* world) : WorldChunkManager(), temperature(nullptr), humidity(nullptr), climateNoise(nullptr), worldObj(world), temperatureRandom(world->getWorldSeed() * 9871LL), humidityRandom(world->getWorldSeed() * 39811LL), climateRandom(world->getWorldSeed() * 0x84a59LL), temperatureNoise(temperatureRandom, 4), humidityNoise(humidityRandom, 4), climateNoiseGenerator(climateRandom, 2), biomesForGeneration(nullptr)
{
    initializeBetaBiomes();
    temperatureBuffer.assign(256, 0.0);
    humidityBuffer.assign(256, 0.0);
    climateBuffer.assign(256, 0.0);
    biomeBuffer.assign(256, nullptr);
    temperature = temperatureBuffer.data();
    humidity = humidityBuffer.data();
    climateNoise = climateBuffer.data();

    std::vector<BiomeGenBase*>& spawn = getBiomesToSpawnIn();
    spawn.clear();
    spawn.push_back(betaBiomes[3]);
    spawn.push_back(betaBiomes[8]);
    spawn.push_back(betaBiomes[6]);
    spawn.push_back(betaBiomes[10]);
}

WorldChunkManagerBeta::~WorldChunkManagerBeta() = default;

BiomeGenBase* WorldChunkManagerBeta::loadedBiomeAt(int x, int z) const
{
    const int chunkX = x >> 4;
    const int chunkZ = z >> 4;
    const std::int64_t key = ChunkCoordIntPair::chunkXZ2Int(chunkX, chunkZ);
    auto it = savedBiomeBlocks.find(key);
    if (it == savedBiomeBlocks.end())
    {
        return nullptr;
    }
    return it->second.biomes[static_cast<std::size_t>((x & 15) * 16 + (z & 15))];
}

void WorldChunkManagerBeta::computeClimate(int x, int z, int width, int height, bool withRainfall)
{
    const std::size_t noiseSize = static_cast<std::size_t>(width) * static_cast<std::size_t>(width);
    temperatureBuffer.assign(noiseSize, 0.0);
    humidityBuffer.assign(noiseSize, 0.0);
    climateBuffer.assign(noiseSize, 0.0);
    biomeBuffer.assign(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), nullptr);

    temperature = temperatureNoise.getTemperatures(temperatureBuffer.data(), x, z, width, width, 0.02500000037252903, 0.02500000037252903, 0.25);
    if (withRainfall)
    {
        humidity = humidityNoise.getTemperatures(humidityBuffer.data(), x, z, width, width, 0.05000000074505806, 0.05000000074505806, 0.33333333333333331);
    }
    climateNoise = climateNoiseGenerator.getTemperatures(climateBuffer.data(), x, z, width, width, 0.25, 0.25, 0.58823529411764708);

    int index = 0;
    for (int xx = 0; xx < width; xx++)
    {
        for (int zz = 0; zz < height; zz++)
        {
            double noise = climateNoise[index] * 1.1 + 0.5;
            double split = 0.01;
            double t = (temperature[index] * 0.15 + 0.7) * (1.0 - split) + noise * split;
            double h = 0.5;
            if (withRainfall)
            {
                split = 0.002;
                h = (humidity[index] * 0.15 + 0.5) * (1.0 - split) + noise * split;
            }
            t = 1.0 - (1.0 - t) * (1.0 - t);
            if (t < 0.0) t = 0.0;
            if (h < 0.0) h = 0.0;
            if (t > 1.0) t = 1.0;
            if (h > 1.0) h = 1.0;
            temperature[index] = t;
            humidity[index] = h;
            if (withRainfall)
            {
                biomeBuffer[static_cast<std::size_t>(index)] = betaClimateBiome(t, h);
            }
            index++;
        }
    }
    temperature = temperatureBuffer.data();
    humidity = humidityBuffer.data();
    climateNoise = climateBuffer.data();
}

BiomeGenBase* WorldChunkManagerBeta::getBiomeGenAt(int i, int j)
{
    if (BiomeGenBase* saved = loadedBiomeAt(i, j))
    {
        return saved;
    }
    computeClimate(i, j, 1, 1, true);
    return biomeBuffer[0];
}

void WorldChunkManagerBeta::getClimateAt(int x, int z, double& adjustedTemperature, double& adjustedHumidity)
{
    computeClimate(x, z, 1, 1, true);
    adjustedTemperature = temperature[0];
    adjustedHumidity = humidity[0];
}

float WorldChunkManagerBeta::getRainfall(int i, int j)
{
    BiomeGenBase* biome = getBiomeGenAt(i, j);
    return biome != nullptr ? biome->rainfall : 0.5f;
}

float* WorldChunkManagerBeta::getRainfall(float* af, int i, int j, int k, int l)
{
    if (af == nullptr)
    {
        af = new float[static_cast<std::size_t>(k) * static_cast<std::size_t>(l)];
    }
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

float WorldChunkManagerBeta::getTemperature(int i, int j, int k)
{
    (void)j;
    // b1.7.3's WorldChunkManager.getTemperature has its own raw-noise path.
    double rawTemperature = 0.0;
    temperatureNoise.getTemperatures(&rawTemperature, i, k, 1, 1, 0.02500000037252903, 0.02500000037252903, 0.5);
    return static_cast<float>(rawTemperature);
}

float WorldChunkManagerBeta::getTemperatureAtHeight(float f, int i)
{
    (void)i;
    return f;
}

float* WorldChunkManagerBeta::initTemperatureCache(int i, int j, int k, int l)
{
    temperatureCache = getTemperatures(temperatureCache, i, j, k, l);
    // getTemperatures is x-major for the generator/snow pass;
    // the renderer's rain grid is x + z * width.
    rendererTemperatureBuffer.resize(static_cast<std::size_t>(k) * static_cast<std::size_t>(l));
    for (int x = 0; x < k; x++)
    {
        for (int z = 0; z < l; z++)
        {
            rendererTemperatureBuffer[static_cast<std::size_t>(x) + static_cast<std::size_t>(z) * static_cast<std::size_t>(k)] = temperatureCache[static_cast<std::size_t>(x) * static_cast<std::size_t>(k) + static_cast<std::size_t>(z)];
        }
    }
    std::copy(rendererTemperatureBuffer.begin(), rendererTemperatureBuffer.end(), temperatureCache);
    return temperatureCache;
}

float* WorldChunkManagerBeta::getTemperatures(float* af, int i, int j, int k, int l)
{
    computeClimate(i, j, k, l, false);
    if (af == nullptr)
    {
        af = new float[static_cast<std::size_t>(k) * static_cast<std::size_t>(l)];
    }
    for (std::size_t index = 0; index < static_cast<std::size_t>(k) * static_cast<std::size_t>(l); index++)
    {
        af[index] = static_cast<float>(temperature[index]);
    }
    return af;
}

BiomeGenBase** WorldChunkManagerBeta::func_35557_b(BiomeGenBase** abiomegenbase, int i, int j, int k, int l)
{
    return getBiomeGenAt(abiomegenbase, i, j, k, l, false);
}

BiomeGenBase** WorldChunkManagerBeta::loadRendererData(int i, int j, int k, int l)
{
    rendererBiomeGenCache = getBiomeGenAt(rendererBiomeGenCache, i, j, k, l, false);
    return rendererBiomeGenCache;
}

BiomeGenBase** WorldChunkManagerBeta::loadBlockGeneratorData(BiomeGenBase** abiomegenbase, int i, int j, int k, int l)
{
    (void)abiomegenbase;
    computeClimate(i, j, k, l, true);
    biomesForGeneration = biomeBuffer.data();
    return biomesForGeneration;
}

BiomeGenBase** WorldChunkManagerBeta::getBiomeGenAt(BiomeGenBase** abiomegenbase, int i, int j, int k, int l, bool flag)
{
    (void)flag;
    computeClimate(i, j, k, l, true);
    BiomeGenBase** out = abiomegenbase;
    if (out == nullptr)
    {
        rendererBiomeBuffer.resize(static_cast<std::size_t>(k) * static_cast<std::size_t>(l));
        out = rendererBiomeBuffer.data();
    }
    // The generation path keeps b1.7.3's x-major climate/biome arrays, but the renderer and BiomeCacheBlock 
    // index these arrays x + z * width. Transpose only this consumer-facing form.
    for (int x = 0; x < k; x++)
    {
        for (int z = 0; z < l; z++)
        {
            out[static_cast<std::size_t>(x) + static_cast<std::size_t>(z) * static_cast<std::size_t>(k)] =
                biomeBuffer[static_cast<std::size_t>(x) * static_cast<std::size_t>(k) + static_cast<std::size_t>(z)];
        }
    }
    return out;
}

bool WorldChunkManagerBeta::areBiomesViable(int i, int j, int k, std::vector<BiomeGenBase*>& list)
{
    int minX = (i - k) >> 2;
    int minZ = (j - k) >> 2;
    int maxX = (i + k) >> 2;
    int maxZ = (j + k) >> 2;
    for (int x = minX; x <= maxX; x++)
    {
        for (int z = minZ; z <= maxZ; z++)
        {
            BiomeGenBase* biome = getBiomeGenAt(x << 2, z << 2);
            if (std::find(list.begin(), list.end(), biome) == list.end())
            {
                return false;
            }
        }
    }
    return true;
}

ChunkPosition* WorldChunkManagerBeta::func_35556_a(int i, int j, int k, std::vector<BiomeGenBase*>& list, RevisionEngine::util::Random& random)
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
            BiomeGenBase* biome = getBiomeGenAt(x << 2, z << 2);
            if (std::find(list.begin(), list.end(), biome) != list.end() &&
                (result == nullptr || random.nextInt(found + 1) == 0))
            {
                result = new ChunkPosition(x << 2, 0, z << 2);
                found++;
            }
        }
    }
    return result;
}

void WorldChunkManagerBeta::cleanupCache()
{
}

void WorldChunkManagerBeta::setBiomeIds(int i, int j, const std::uint8_t* ids, int count)
{
    if (ids == nullptr)
    {
        return;
    }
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
    savedBiomeBlocks[ChunkCoordIntPair::chunkXZ2Int(i, j)] = block;
}

void WorldChunkManagerBeta::getBiomeIds(int baseX, int baseZ, std::vector<std::uint8_t>& out)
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

ChunkProviderBeta::ChunkProviderBeta(World* world, std::int64_t seed, bool mapFeatures, BetaDimensionStyle style) : worldObj(world), dimensionStyle(style), rand(new RevisionEngine::util::Random(seed)), mapFeaturesEnabled(mapFeatures), noise1(new NoiseGeneratorOctaves(*rand, 16)), noise2(new NoiseGeneratorOctaves(*rand, 16)), noise3(new NoiseGeneratorOctaves(*rand, 8)), noise4(new NoiseGeneratorOctaves(*rand, 4)), noise7(new NoiseGeneratorOctaves(*rand, 4)), noise5(new NoiseGeneratorOctaves(*rand, 10)), noise6(new NoiseGeneratorOctaves(*rand, 16)), treeNoise(new NoiseGeneratorOctaves(*rand, 8)), caveGenerator(new MapGenCavesBeta()), noiseField(nullptr), noiseField1(new double[425]), noiseField2(new double[425]), noiseField3(new double[425]), climateScaleNoise(new double[25]), climateDepthNoise(new double[25]), treeNoiseBuffer(new double[1]), sandNoise(new double[256]), gravelNoise(new double[256]), stoneNoise(new double[256]), generatedTemperatures(new float[256]), biomesForGeneration(nullptr)
{
}

ChunkProviderBeta::~ChunkProviderBeta()
{
    delete rand;
    delete noise1;
    delete noise2;
    delete noise3;
    delete noise4;
    delete noise5;
    delete noise6;
    delete noise7;
    delete treeNoise;
    delete caveGenerator;
    delete[] noiseField;
    delete[] noiseField1;
    delete[] noiseField2;
    delete[] noiseField3;
    delete[] climateScaleNoise;
    delete[] climateDepthNoise;
    delete[] treeNoiseBuffer;
    delete[] sandNoise;
    delete[] gravelNoise;
    delete[] stoneNoise;
    delete[] generatedTemperatures;
}

void ChunkProviderBeta::generateTerrain(int chunkX, int chunkZ, std::uint8_t* blocks, BiomeGenBase** biomes, const double* temperatures)
{
    (void)biomes;
    const bool consoleFalloff = dimensionStyle == BetaDimensionStyle::OVERWORLD && worldObj->getWorldInfo()->getWorldSize() == EnumWorldSize::CONSOLE;
    const int worldMin = consoleFalloff ? worldObj->getWorldMinBlock() : 0;
    const int worldMax = consoleFalloff ? worldObj->getWorldMaxBlock() : 0;
    const int width = 4;
    const int height = 17;
    const int depth = 5;
    noiseField = initializeNoiseField(noiseField, chunkX * width, 0, chunkZ * width, depth, height, depth);
    for (int x = 0; x < width; x++)
    {
        for (int z = 0; z < width; z++)
        {
            for (int y = 0; y < 16; y++)
            {
                double step = 0.125;
                double s0 = noiseField[((x + 0) * depth + (z + 0)) * height + (y + 0)];
                double s1 = noiseField[((x + 0) * depth + (z + 1)) * height + (y + 0)];
                double s2 = noiseField[((x + 1) * depth + (z + 0)) * height + (y + 0)];
                double s3 = noiseField[((x + 1) * depth + (z + 1)) * height + (y + 0)];
                double s0a = (noiseField[((x + 0) * depth + (z + 0)) * height + (y + 1)] - s0) * step;
                double s1a = (noiseField[((x + 0) * depth + (z + 1)) * height + (y + 1)] - s1) * step;
                double s2a = (noiseField[((x + 1) * depth + (z + 0)) * height + (y + 1)] - s2) * step;
                double s3a = (noiseField[((x + 1) * depth + (z + 1)) * height + (y + 1)] - s3) * step;

                for (int yy = 0; yy < 8; yy++)
                {
                    double yStep = 0.25;
                    double v0 = s0;
                    double v1 = s1;
                    double x0 = (s2 - s0) * yStep;
                    double x1 = (s3 - s1) * yStep;
                    for (int xx = 0; xx < 4; xx++)
                    {
                        int index = (xx + x * 4) << worldObj->xShift | (z * 4) << worldObj->heightShift | (y * 8 + yy);
                        const int stride = 1 << worldObj->heightShift;
                        double zStep = 0.25;
                        double value = v0;
                        double zDelta = (v1 - v0) * zStep;
                        for (int zz = 0; zz < 4; zz++)
                        {
                            double temperature = temperatures[(x * 4 + xx) * 16 + (z * 4 + zz)];
                            const int blockY = y * 8 + yy;
                            double falloff = 0.0;
                            bool edgeColumn = false;
                            if (consoleFalloff)
                            {
                                const int blockX = chunkX * 16 + x * 4 + xx;
                                const int blockZ = chunkZ * 16 + z * 4 + zz;
                                int edgeDistance = blockX - worldMin;
                                if (worldMax - 1 - blockX < edgeDistance) edgeDistance = worldMax - 1 - blockX;
                                if (blockZ - worldMin < edgeDistance) edgeDistance = blockZ - worldMin;
                                if (worldMax - 1 - blockZ < edgeDistance) edgeDistance = worldMax - 1 - blockZ;
                                edgeColumn = edgeDistance == 0;
                                if (edgeDistance < 32)
                                {
                                    falloff = static_cast<double>(32 - edgeDistance) / 32.0 * 128.0;
                                }
                            }

                            int block = 0;
                            if (blockY < BETA_SEA_LEVEL)
                            {
                                // The console edge is ocean, not a frozen wall.
                                block = falloff == 0.0 && temperature < 0.5 && blockY >= BETA_SEA_LEVEL - 1 ? Block::ice->blockID : Block::waterStill->blockID;
                            }
                            if (value > falloff)
                            {
                                block = Block::stone->blockID;
                            }
                            if (edgeColumn)
                            {
                                // Match console's guaranteed rock foundation
                                // and water column on the final block.
                                if (blockY <= BETA_SEA_LEVEL - 10)
                                {
                                    block = Block::stone->blockID;
                                }
                                else if (blockY < BETA_SEA_LEVEL)
                                {
                                    block = Block::waterStill->blockID;
                                }
                            }
                            blocks[index] = static_cast<std::uint8_t>(block);
                            index += stride;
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

void ChunkProviderBeta::replaceBlocksForBiome(int chunkX, int chunkZ, std::uint8_t* blocks, BiomeGenBase** biomes)
{
    const double scale = 0.03125;
    sandNoise = noise4->generateNoiseOctaves(sandNoise, chunkX * 16, chunkZ * 16, 0, 16, 16, 1, scale, scale, 1.0);
    gravelNoise = noise4->generateNoiseOctaves(gravelNoise, chunkX * 16, 109.0134, chunkZ * 16, 16, 1, 16, scale, 1.0, scale);
    stoneNoise = noise7->generateNoiseOctaves(stoneNoise, chunkX * 16, chunkZ * 16, 0, 16, 16, 1, scale * 2.0, scale * 2.0, scale * 2.0);

    for (int x = 0; x < 16; x++)
    {
        for (int z = 0; z < 16; z++)
        {
            BiomeGenBase* biome = biomes[x * 16 + z];
            bool sand = sandNoise[x * 16 + z] + rand->nextDouble() * 0.2 > 0.0;
            bool gravel = gravelNoise[x * 16 + z] + rand->nextDouble() * 0.2 > 3.0;
            int runDepth = static_cast<int>(stoneNoise[x * 16 + z] / 3.0 + 3.0 + rand->nextDouble() * 0.25);
            int run = -1;
            std::int8_t top = biome != nullptr ? biome->topBlock : static_cast<std::int8_t>(Block::grass->blockID);
            std::int8_t filler = biome != nullptr ? biome->fillerBlock : static_cast<std::int8_t>(Block::dirt->blockID);

            for (int y = 127; y >= 0; y--)
            {
                int index = (x * 16 + z) * BETA_HEIGHT + y;
                if (y <= rand->nextInt(5))
                {
                    blocks[index] = static_cast<std::uint8_t>(Block::bedrock->blockID);
                    continue;
                }
                std::uint8_t old = blocks[index];
                if (old == 0)
                {
                    run = -1;
                    continue;
                }
                if (old != static_cast<std::uint8_t>(Block::stone->blockID))
                {
                    continue;
                }
                if (run == -1)
                {
                    if (runDepth <= 0)
                    {
                        top = 0;
                        filler = static_cast<std::int8_t>(Block::stone->blockID);
                    }
                    else if (y >= BETA_SEA_LEVEL - 4 && y <= BETA_SEA_LEVEL + 1)
                    {
                        top = biome != nullptr ? biome->topBlock : static_cast<std::int8_t>(Block::grass->blockID);
                        filler = biome != nullptr ? biome->fillerBlock : static_cast<std::int8_t>(Block::dirt->blockID);
                        if (gravel)
                        {
                            top = 0;
                            filler = static_cast<std::int8_t>(Block::gravel->blockID);
                        }
                        if (sand)
                        {
                            top = static_cast<std::int8_t>(Block::sand->blockID);
                            filler = static_cast<std::int8_t>(Block::sand->blockID);
                        }
                    }
                    if (y < BETA_SEA_LEVEL && top == 0)
                    {
                        top = static_cast<std::int8_t>(Block::waterStill->blockID);
                    }
                    run = runDepth;
                    blocks[index] = static_cast<std::uint8_t>(y >= BETA_SEA_LEVEL - 1 ? top : filler);
                    continue;
                }
                if (run <= 0)
                {
                    continue;
                }
                run--;
                blocks[index] = static_cast<std::uint8_t>(filler);
                if (run == 0 && filler == static_cast<std::int8_t>(Block::sand->blockID))
                {
                    run = rand->nextInt(4);
                    filler = static_cast<std::int8_t>(Block::sandStone->blockID);
                }
            }
        }
    }
}

double* ChunkProviderBeta::initializeNoiseField(double* out, int x, int y, int z, int width, int height, int depth)
{
    if (out == nullptr)
    {
        out = new double[static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * static_cast<std::size_t>(depth)];
    }
    const double scale = 684.412;
    climateScaleNoise = noise5->func_4109_a(climateScaleNoise, x, z, width, depth, 1.121, 1.121, 0.5);
    climateDepthNoise = noise6->func_4109_a(climateDepthNoise, x, z, width, depth, 200.0, 200.0, 0.5);
    noiseField3 = noise3->generateNoiseOctaves(noiseField3, x, y, z, width, height, depth, scale / 80.0, scale / 160.0, scale / 80.0);
    noiseField1 = noise1->generateNoiseOctaves(noiseField1, x, y, z, width, height, depth, scale, scale, scale);
    noiseField2 = noise2->generateNoiseOctaves(noiseField2, x, y, z, width, height, depth, scale, scale, scale);
    (void)noise4;

    WorldChunkManagerBeta* manager = static_cast<WorldChunkManagerBeta*>(worldObj->getWorldChunkManager());
    const double* temperatures = manager->temperature;
    const double* humidity = manager->humidity;
    int noiseIndex = 0;
    int climateIndex = 0;
    for (int xx = 0; xx < width; xx++)
    {
        int climateX = xx * (16 / width) + (16 / width) / 2;
        for (int zz = 0; zz < depth; zz++)
        {
            int climateZ = zz * (16 / width) + (16 / width) / 2;
            double t = temperatures[climateX * 16 + climateZ];
            double h = humidity[climateX * 16 + climateZ] * t;
            double humidityFactor = 1.0 - h;
            humidityFactor *= humidityFactor;
            humidityFactor *= humidityFactor;
            humidityFactor = 1.0 - humidityFactor;
            double scaleValue = (climateScaleNoise[climateIndex] + 256.0) / 512.0;
            scaleValue *= humidityFactor;
            if (scaleValue > 1.0) scaleValue = 1.0;
            double depthValue = climateDepthNoise[climateIndex] / 8000.0;
            if (depthValue < 0.0) depthValue = -depthValue * 0.3;
            depthValue = depthValue * 3.0 - 2.0;
            if (depthValue < 0.0)
            {
                depthValue /= 2.0;
                if (depthValue < -1.0) depthValue = -1.0;
                depthValue /= 1.4;
                depthValue /= 2.0;
                scaleValue = 0.0;
            }
            else
            {
                if (depthValue > 1.0) depthValue = 1.0;
                depthValue /= 8.0;
            }
            if (scaleValue < 0.0) scaleValue = 0.0;
            scaleValue += 0.5;
            depthValue = depthValue * height / 16.0;
            double center = height / 2.0 + depthValue * 4.0;
            climateIndex++;
            for (int yy = 0; yy < height; yy++)
            {
                double value = 0.0;
                double vertical = (yy - center) * 12.0 / scaleValue;
                if (vertical < 0.0) vertical *= 4.0;
                double n1 = noiseField1[noiseIndex] / 512.0;
                double n2 = noiseField2[noiseIndex] / 512.0;
                double blend = (noiseField3[noiseIndex] / 10.0 + 1.0) / 2.0;
                if (blend < 0.0) value = n1;
                else if (blend > 1.0) value = n2;
                else value = n1 + (n2 - n1) * blend;
                value -= vertical;
                if (yy > height - 4)
                {
                    double slide = static_cast<float>(yy - (height - 4)) / 3.0f;
                    value = value * (1.0 - slide) + -10.0 * slide;
                }
                out[noiseIndex] = value;
                noiseIndex++;
            }
        }
    }
    return out;
}

WorldGenerator* ChunkProviderBeta::treeForBiome(BiomeGenBase* biome)
{
    if (biome == betaBiome(ClimateBiomeKind::BETA_FOREST))
    {
        if (rand->nextInt(5) == 0) return new WorldGenForest(false);
        if (rand->nextInt(3) == 0) return new WorldGenBigTree(false);
        return new WorldGenTrees(false);
    }
    if (biome == betaBiome(ClimateBiomeKind::BETA_RAINFOREST))
    {
        if (rand->nextInt(3) == 0) return new WorldGenBigTree(false);
        return new WorldGenTrees(false);
    }
    if (biome == betaBiome(ClimateBiomeKind::BETA_TAIGA))
    {
        if (rand->nextInt(3) == 0) return new WorldGenTaiga1();
        return new WorldGenTaiga2(false);
    }
    if (rand->nextInt(10) == 0) return new WorldGenBigTree(false);
    return new WorldGenTrees(false);
}

int ChunkProviderBeta::topSolidBlock(int x, int z)
{
    int y = BETA_HEIGHT - 1;
    while (y > 0)
    {
        Material* material = worldObj->getBlockMaterial(x, y, z);
        if (material != nullptr && material->getIsSolid())
        {
            break;
        }
        y--;
    }
    while (y > 0)
    {
        const int id = worldObj->getBlockId(x, y, z);
        Material* material = Material::air;
        if (id > 0 && id < static_cast<int>(Block::blocksList.size()) && Block::blocksList[id] != nullptr)
        {
            material = Block::blocksList[id]->blockMaterial;
        }
        if (id == 0 || material == nullptr || !material->getIsSolid())
        {
            y--;
        }
        else
        {
            return y + 1;
        }
    }
    return -1;
}

Chunk* ChunkProviderBeta::createConsoleBorderChunk(int chunkX, int chunkZ)
{
    std::uint8_t* blocks = new std::uint8_t[16 * worldObj->worldHeight * 16]();
    const int sea = worldObj->seaLevel;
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
                else if (y <= sea)
                {
                    // Beta's generated coast fills through sea so
                    // the fake continuation must not stop a block short.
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

void ChunkProviderBeta::generateSkyIslandTerrain(
    int chunkX, int chunkZ, std::uint8_t* blocks, BiomeGenBase** biomes)
{
    (void)biomes;
    constexpr int gridWidth = 3;
    constexpr int gridDepth = 3;
    constexpr int gridHeight = 33;
    constexpr int horizontalCell = 8;
    constexpr int verticalCell = 4;
    constexpr int latticeSize = gridWidth * gridHeight * gridDepth;

    // b1.7.3's unused ChunkProviderSky is the sky-island generator. It samples
    // a 3x33x3 density lattice two blocks apart, then trims each column with a
    // steep -30 taper instead of using the later End's radial island.
    std::array<double, gridWidth * gridDepth> climateScale{};
    std::array<double, gridWidth * gridDepth> climateDepth{};
    std::array<double, latticeSize> blendBuffer{};
    std::array<double, latticeSize> lowBuffer{};
    std::array<double, latticeSize> highBuffer{};
    std::array<double, latticeSize> density{};

    const int noiseX = chunkX * 2;
    const int noiseZ = chunkZ * 2;
    const double horizontalScale = 684.412 * 2.0;
    const double verticalScale = 684.412;

    noise5->func_4109_a(climateScale.data(), noiseX, noiseZ, gridWidth, gridDepth, 1.121, 1.121, 0.5);
    noise6->func_4109_a(climateDepth.data(), noiseX, noiseZ, gridWidth, gridDepth, 200.0, 200.0, 0.5);
    noise3->generateNoiseOctaves(blendBuffer.data(), noiseX, 0, noiseZ, gridWidth, gridHeight, gridDepth, horizontalScale / 80.0, verticalScale / 160.0, horizontalScale / 80.0);
    noise1->generateNoiseOctaves(lowBuffer.data(), noiseX, 0, noiseZ, gridWidth, gridHeight, gridDepth, horizontalScale, verticalScale, horizontalScale);
    noise2->generateNoiseOctaves(highBuffer.data(), noiseX, 0, noiseZ, gridWidth, gridHeight, gridDepth, horizontalScale, verticalScale, horizontalScale);

    WorldChunkManagerBeta* manager = static_cast<WorldChunkManagerBeta*>(worldObj->getWorldChunkManager());
    const double* temperatures = manager->temperature;
    const double* humidities = manager->humidity;
    constexpr int climateStride = 16 / gridWidth;

    int index = 0;
    for (int gx = 0; gx < gridWidth; gx++)
    {
        for (int gz = 0; gz < gridDepth; gz++)
        {
            const int column = gx + gz * gridWidth;
            const int climateX = gx * climateStride + climateStride / 2;
            const int climateZ = gz * climateStride + climateStride / 2;
            const double temperature = temperatures[climateX * 16 + climateZ];
            const double humidity = humidities[climateX * 16 + climateZ] * temperature;

            double humidityFactor = 1.0 - humidity;
            humidityFactor *= humidityFactor;
            humidityFactor *= humidityFactor;
            humidityFactor = 1.0 - humidityFactor;

            double scale = (climateScale[column] + 256.0) / 512.0;
            scale *= humidityFactor;
            if (scale > 1.0)
            {
                scale = 1.0;
            }
            if (scale < 0.0)
            {
                scale = 0.0;
            }
            scale += 0.5;

            for (int gy = 0; gy < gridHeight; gy++)
            {
                const double low = lowBuffer[index] / 512.0;
                const double high = highBuffer[index] / 512.0;
                const double blend = (blendBuffer[index] / 10.0 + 1.0) / 2.0;
                double value;
                if (blend < 0.0)
                {
                    value = low;
                }
                else if (blend > 1.0)
                {
                    value = high;
                }
                else
                {
                    value = low + (high - low) * blend;
                }
                // ChunkProviderSky computes a vertical-distance term here but
                // never subtracts it from the density; the ceiling and lower
                // tapers below are what carve the sky-island shape.
                value -= 8.0;

                // ChunkProviderSky's 32-layer ceiling taper. This is the
                // -30 shear that gives the b1.7.3 sky dimension its islands,
                // not TheEndLevelRandomLevelSource's -3000 radial shear.
                if (gy > gridHeight - 32)
                {
                    const double slide =
                        static_cast<double>(gy - (gridHeight - 32)) / 31.0;
                    value = value * (1.0 - slide) - 30.0 * slide;
                }
                if (gy < 8)
                {
                    const double slide = static_cast<double>(8 - gy) / 7.0;
                    value = value * (1.0 - slide) - 30.0 * slide;
                }
                density[index] = value;
                index++;
            }
        }
    }

    for (int xc = 0; xc < 2; xc++)
    {
        for (int zc = 0; zc < 2; zc++)
        {
            for (int yc = 0; yc < gridHeight - 1; yc++)
            {
                const double s0 = density[((xc + 0) * gridDepth + (zc + 0)) * gridHeight + yc];
                const double s1 = density[((xc + 0) * gridDepth + (zc + 1)) * gridHeight + yc];
                const double s2 = density[((xc + 1) * gridDepth + (zc + 0)) * gridHeight + yc];
                const double s3 = density[((xc + 1) * gridDepth + (zc + 1)) * gridHeight + yc];
                const double s0a = (density[((xc + 0) * gridDepth + (zc + 0)) * gridHeight + yc + 1] - s0) / verticalCell;
                const double s1a = (density[((xc + 0) * gridDepth + (zc + 1)) * gridHeight + yc + 1] - s1) / verticalCell;
                const double s2a = (density[((xc + 1) * gridDepth + (zc + 0)) * gridHeight + yc + 1] - s2) / verticalCell;
                const double s3a = (density[((xc + 1) * gridDepth + (zc + 1)) * gridHeight + yc + 1] - s3) / verticalCell;

                for (int y = 0; y < verticalCell; y++)
                {
                    const double v0 = s0 + s0a * y;
                    const double v1 = s1 + s1a * y;
                    const double v2 = s2 + s2a * y;
                    const double v3 = s3 + s3a * y;
                    for (int x = 0; x < horizontalCell; x++)
                    {
                        const double tx = static_cast<double>(x) / horizontalCell;
                        const double a = v0 + (v2 - v0) * tx;
                        const double b = v1 + (v3 - v1) * tx;
                        for (int z = 0; z < horizontalCell; z++)
                        {
                            const double tz = static_cast<double>(z) / horizontalCell;
                            const double value = a + (b - a) * tz;
                            const int blockY = yc * verticalCell + y;
                            if (value > 0.0 && blockY >= 0 && blockY < BETA_HEIGHT)
                            {
                                const int blockX = xc * horizontalCell + x;
                                const int blockZ = zc * horizontalCell + z;
                                blocks[(blockX * 16 + blockZ) * BETA_HEIGHT + blockY] =
                                    static_cast<std::uint8_t>(Block::stone->blockID);
                            }
                        }
                    }
                }
            }
        }
    }
}

void ChunkProviderBeta::applySkyIslandSurfaces(
    int chunkX, int chunkZ, std::uint8_t* blocks, BiomeGenBase** biomes)
{
    const double noiseScale = 0.03125;
    stoneNoise = noise7->generateNoiseOctaves(stoneNoise, chunkX * 16, chunkZ * 16, 0, 16, 16, 1, noiseScale * 2.0, noiseScale * 2.0, noiseScale * 2.0);

    for (int x = 0; x < 16; x++)
    {
        for (int z = 0; z < 16; z++)
        {
            BiomeGenBase* biome = biomes != nullptr ? biomes[x * 16 + z] : nullptr;
            std::int8_t topBlock = biome != nullptr ? biome->topBlock : static_cast<std::int8_t>(Block::grass->blockID);
            std::int8_t fillerBlock = biome != nullptr ? biome->fillerBlock : static_cast<std::int8_t>(Block::dirt->blockID);
            const int runDepth = static_cast<int>(stoneNoise[x * 16 + z] / 3.0 + 3.0 + rand->nextDouble() * 0.25);
            int run = -1;

            for (int y = BETA_HEIGHT - 1; y >= 0; y--)
            {
                const int offset = (x * 16 + z) * BETA_HEIGHT + y;
                const std::uint8_t old = blocks[offset];
                if (old == 0)
                {
                    run = -1;
                    continue;
                }
                if (old != static_cast<std::uint8_t>(Block::stone->blockID))
                {
                    continue;
                }
                if (run == -1)
                {
                    if (runDepth <= 0)
                    {
                        topBlock = 0;
                        fillerBlock = static_cast<std::int8_t>(Block::stone->blockID);
                    }
                    run = runDepth;
                    blocks[offset] = static_cast<std::uint8_t>(topBlock);
                    continue;
                }
                if (run <= 0)
                {
                    continue;
                }
                run--;
                blocks[offset] = static_cast<std::uint8_t>(fillerBlock);
                if (run == 0 && fillerBlock == static_cast<std::int8_t>(Block::sand->blockID))
                {
                    run = rand->nextInt(4);
                    fillerBlock = static_cast<std::int8_t>(Block::sandStone->blockID);
                }
            }
        }
    }
}

Chunk* ChunkProviderBeta::provideChunk(int i, int j)
{
    if (dimensionStyle == BetaDimensionStyle::END)
    {
        if (worldObj->isFiniteWorld() && !worldObj->isWithinWorldChunkBounds(i, j))
        {
            return new EmptyChunk(worldObj, i, j);
        }

        // No End-only radius gate: on an infinite map the sky-island field
        // continues exactly as the overworld's terrain does.
        rand->setSeed(static_cast<std::int64_t>(i) * 0x4f9939f508LL + static_cast<std::int64_t>(j) * 0x1ef1565bd5LL);
        std::uint8_t* blocks = new std::uint8_t[16 * BETA_HEIGHT * 16]();
        Chunk* chunk = new Chunk(worldObj, blocks, i, j);
        WorldChunkManagerBeta* manager = static_cast<WorldChunkManagerBeta*>(worldObj->getWorldChunkManager());
        biomesForGeneration = manager->loadBlockGeneratorData(biomesForGeneration, i * 16, j * 16, 16, 16);
        generateSkyIslandTerrain(i, j, blocks, biomesForGeneration);
        applySkyIslandSurfaces(i, j, blocks, biomesForGeneration);
        caveGenerator->generate(this, worldObj, i, j, blocks);
        chunk->generateSkylightMap();
        return chunk;
    }
    else if (worldObj->isFiniteWorld() && !worldObj->isWithinWorldChunkBounds(i, j))
    {
        if (worldObj->getWorldInfo()->getWorldSize() == EnumWorldSize::POCKET)
        {
            return new EmptyChunk(worldObj, i, j);
        }
        return createConsoleBorderChunk(i, j);
    }

    rand->setSeed(static_cast<std::int64_t>(i) * 0x4f9939f508LL + static_cast<std::int64_t>(j) * 0x1ef1565bd5LL);
    std::uint8_t* blocks = new std::uint8_t[16 * BETA_HEIGHT * 16]();
    Chunk* chunk = new Chunk(worldObj, blocks, i, j);
    WorldChunkManagerBeta* manager = static_cast<WorldChunkManagerBeta*>(worldObj->getWorldChunkManager());
    biomesForGeneration = manager->loadBlockGeneratorData(biomesForGeneration, i * 16, j * 16, 16, 16);
    const double* temperatures = manager->temperature;
    generateTerrain(i, j, blocks, biomesForGeneration, temperatures);
    replaceBlocksForBiome(i, j, blocks, biomesForGeneration);
    caveGenerator->generate(this, worldObj, i, j, blocks);
    chunk->generateSkylightMap();
    return chunk;
}

void ChunkProviderBeta::populate(IChunkProvider* ichunkprovider, int i, int j)
{
    (void)ichunkprovider;
    if (worldObj->isFiniteWorld() && !worldObj->isWithinWorldChunkBounds(i, j))
    {
        return;
    }
    BlockSand::fallInstantly = true;
    int x = i * 16;
    int z = j * 16;
    WorldChunkManagerBeta* manager = static_cast<WorldChunkManagerBeta*>(worldObj->getWorldChunkManager());
    BiomeGenBase* biome = manager->getBiomeGenAt(x + 16, z + 16);
    rand->setSeed(worldObj->getWorldSeed());
    std::int64_t scaleX = (rand->nextLong() / 2L) * 2L + 1L;
    std::int64_t scaleZ = (rand->nextLong() / 2L) * 2L + 1L;
    rand->setSeed(static_cast<std::int64_t>(i) * scaleX + static_cast<std::int64_t>(j) * scaleZ ^ worldObj->getWorldSeed());

    if (rand->nextInt(4) == 0)
    {
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16) + 8;
        (new WorldGenLakes(Block::waterStill->blockID))->generate(worldObj, *rand, px, py, pz);
    }
    if (rand->nextInt(8) == 0)
    {
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(rand->nextInt(120) + 8);
        int pz = z + rand->nextInt(16) + 8;
        if (py < BETA_SEA_LEVEL || rand->nextInt(10) == 0)
        {
            (new WorldGenLakes(Block::lavaStill->blockID))->generate(worldObj, *rand, px, py, pz);
        }
    }
    for (int k = 0; k < 8; k++)
    {
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16) + 8;
        (new WorldGenDungeons())->generate(worldObj, *rand, px, py, pz);
    }
    for (int k = 0; k < 10; k++)
    {
        int px = x + rand->nextInt(16);
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16);
        (new WorldGenClay(32))->generate(worldObj, *rand, px, py, pz);
    }
    for (int k = 0; k < 20; k++)
    {
        int px = x + rand->nextInt(16);
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16);
        (new WorldGenMinable(Block::dirt->blockID, 32))->generate(worldObj, *rand, px, py, pz);
    }
    for (int k = 0; k < 10; k++)
    {
        int px = x + rand->nextInt(16);
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16);
        (new WorldGenMinable(Block::gravel->blockID, 32))->generate(worldObj, *rand, px, py, pz);
    }
    for (int k = 0; k < 20; k++)
    {
        int px = x + rand->nextInt(16);
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16);
        (new WorldGenMinable(Block::oreCoal->blockID, 16))->generate(worldObj, *rand, px, py, pz);
    }
    for (int k = 0; k < 20; k++)
    {
        int px = x + rand->nextInt(16);
        int py = rand->nextInt(64);
        int pz = z + rand->nextInt(16);
        (new WorldGenMinable(Block::oreIron->blockID, 8))->generate(worldObj, *rand, px, py, pz);
    }
    for (int k = 0; k < 2; k++)
    {
        int px = x + rand->nextInt(16);
        int py = rand->nextInt(32);
        int pz = z + rand->nextInt(16);
        (new WorldGenMinable(Block::oreGold->blockID, 8))->generate(worldObj, *rand, px, py, pz);
    }
    for (int k = 0; k < 8; k++)
    {
        int px = x + rand->nextInt(16);
        int py = rand->nextInt(16);
        int pz = z + rand->nextInt(16);
        (new WorldGenMinable(Block::oreRedstone->blockID, 7))->generate(worldObj, *rand, px, py, pz);
    }
    for (int k = 0; k < 1; k++)
    {
        int px = x + rand->nextInt(16);
        int py = rand->nextInt(16);
        int pz = z + rand->nextInt(16);
        (new WorldGenMinable(Block::oreDiamond->blockID, 7))->generate(worldObj, *rand, px, py, pz);
    }
    for (int k = 0; k < 1; k++)
    {
        int px = x + rand->nextInt(16);
        int py = rand->nextInt(16) + rand->nextInt(16);
        int pz = z + rand->nextInt(16);
        (new WorldGenMinable(Block::oreLapis->blockID, 6))->generate(worldObj, *rand, px, py, pz);
    }

    const double treeDensity = treeNoise->func_806_a(static_cast<double>(x) * 0.5, static_cast<double>(z) * 0.5);
    int oFor = static_cast<int>((treeDensity / 8.0 + rand->nextDouble() * 4.0 + 4.0) / 3.0);
    int trees = 0;
    if (rand->nextInt(10) == 0) trees++;
    if (biome == betaBiome(ClimateBiomeKind::BETA_FOREST) || biome == betaBiome(ClimateBiomeKind::BETA_RAINFOREST) || biome == betaBiome(ClimateBiomeKind::BETA_TAIGA)) trees += oFor + 5;
    if (biome == betaBiome(ClimateBiomeKind::BETA_SEASONAL_FOREST)) trees += oFor + 2;
    if (biome == betaBiome(ClimateBiomeKind::BETA_DESERT) || biome == betaBiome(ClimateBiomeKind::BETA_TUNDRA) || biome == betaBiome(ClimateBiomeKind::BETA_PLAINS)) trees -= 20;

    for (int k = 0; k < trees; k++)
    {
        int px = x + rand->nextInt(16) + 8;
        int pz = z + rand->nextInt(16) + 8;
        int py = worldObj->getHeightValue(px, pz);
        WorldGenerator* generator = treeForBiome(biome);
        generator->func_517_a(1.0, 1.0, 1.0);
        generator->generate(worldObj, *rand, px, py, pz);
        delete generator;
    }

    int yellowFlowers = 0;
    if (biome == betaBiome(ClimateBiomeKind::BETA_FOREST) || biome == betaBiome(ClimateBiomeKind::BETA_TAIGA)) yellowFlowers = 2;
    if (biome == betaBiome(ClimateBiomeKind::BETA_SEASONAL_FOREST)) yellowFlowers = 4;
    if (biome == betaBiome(ClimateBiomeKind::BETA_PLAINS)) yellowFlowers = 3;
    for (int k = 0; k < yellowFlowers; k++)
    {
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16) + 8;
        (new WorldGenFlowers(Block::plantYellow->blockID))->generate(worldObj, *rand, px, py, pz);
    }

    int grass = 0;
    if (biome == betaBiome(ClimateBiomeKind::BETA_FOREST) || biome == betaBiome(ClimateBiomeKind::BETA_RAINFOREST) || biome == betaBiome(ClimateBiomeKind::BETA_SEASONAL_FOREST) || biome == betaBiome(ClimateBiomeKind::BETA_PLAINS)) grass = biome == betaBiome(ClimateBiomeKind::BETA_PLAINS) || biome == betaBiome(ClimateBiomeKind::BETA_RAINFOREST) ? 10 : 2;
    if (biome == betaBiome(ClimateBiomeKind::BETA_TAIGA)) grass = 1;
    for (int k = 0; k < grass; k++)
    {
        int metadata = 1;
        if (biome == betaBiome(ClimateBiomeKind::BETA_RAINFOREST) && rand->nextInt(3) != 0) metadata = 2;
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16) + 8;
        (new WorldGenTallGrass(Block::tallGrass->blockID, metadata))->generate(worldObj, *rand, px, py, pz);
    }

    if (biome == betaBiome(ClimateBiomeKind::BETA_DESERT))
    {
        for (int k = 0; k < 2; k++)
        {
            int px = x + rand->nextInt(16) + 8;
            int py = rand->nextInt(BETA_HEIGHT);
            int pz = z + rand->nextInt(16) + 8;
            (new WorldGenDeadBush(Block::deadBush->blockID))->generate(worldObj, *rand, px, py, pz);
        }
    }
    if (rand->nextInt(2) == 0)
    {
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16) + 8;
        (new WorldGenFlowers(Block::plantRed->blockID))->generate(worldObj, *rand, px, py, pz);
    }
    if (rand->nextInt(4) == 0)
    {
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16) + 8;
        (new WorldGenFlowers(Block::mushroomBrown->blockID))->generate(worldObj, *rand, px, py, pz);
    }
    if (rand->nextInt(8) == 0)
    {
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16) + 8;
        (new WorldGenFlowers(Block::mushroomRed->blockID))->generate(worldObj, *rand, px, py, pz);
    }
    for (int k = 0; k < 10; k++)
    {
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16) + 8;
        (new WorldGenReed())->generate(worldObj, *rand, px, py, pz);
    }
    if (rand->nextInt(32) == 0)
    {
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(BETA_HEIGHT);
        int pz = z + rand->nextInt(16) + 8;
        (new WorldGenPumpkin())->generate(worldObj, *rand, px, py, pz);
    }
    if (biome == betaBiome(ClimateBiomeKind::BETA_DESERT))
    {
        for (int k = 0; k < 10; k++)
        {
            int px = x + rand->nextInt(16) + 8;
            int py = rand->nextInt(BETA_HEIGHT);
            int pz = z + rand->nextInt(16) + 8;
            (new WorldGenCactus())->generate(worldObj, *rand, px, py, pz);
        }
    }
    for (int k = 0; k < 50; k++)
    {
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(rand->nextInt(120) + 8);
        int pz = z + rand->nextInt(16) + 8;
        (new WorldGenLiquids(Block::waterMoving->blockID))->generate(worldObj, *rand, px, py, pz);
    }
    for (int k = 0; k < 20; k++)
    {
        int px = x + rand->nextInt(16) + 8;
        int py = rand->nextInt(rand->nextInt(rand->nextInt(112) + 8) + 8);
        int pz = z + rand->nextInt(16) + 8;
        (new WorldGenLiquids(Block::lavaMoving->blockID))->generate(worldObj, *rand, px, py, pz);
    }

    for (int px = x + 8; px < x + 8 + 16; px++)
    {
        for (int pz = z + 8; pz < z + 8 + 16; pz++)
        {
            int top = topSolidBlock(px, pz);
            Material* groundMaterial = top > 0 ? worldObj->getBlockMaterial(px, top - 1, pz) : nullptr;
            if (worldObj->isPrecipitationColdAt(px, top, pz) && top > 0 && top < BETA_HEIGHT &&
                worldObj->isAirBlock(px, top, pz) &&
                groundMaterial != nullptr && groundMaterial->getIsSolid() &&
                groundMaterial != Material::ice)
            {
                worldObj->setBlockWithNotify(px, top, pz, Block::snow->blockID);
            }
        }
    }
    BlockSand::fallInstantly = false;

    // Beta's monster-room houses are part of the overworld world type rather
    // than a map feature: they keep generating when "Generate Structures" is off.
    const WorldInfo* worldInfo = worldObj->getWorldInfo();
    const bool betaWorldType = worldInfo != nullptr && worldInfo->func_46133_t() == EnumWorldType::BETA;
    if (betaWorldType && rand->nextInt(64) == 0)
    {
        for (int attempt = 0; attempt < 8; attempt++)
        {
            const int px = x + rand->nextInt(16) + 8;
            const int pz = z + rand->nextInt(16) + 8;
            if (WorldGenHouse().generate(worldObj, *rand, px, worldObj->getHeightValue(px, pz), pz))
            {
                break;
            }
        }
    }
}

Chunk* ChunkProviderBeta::loadChunk(int i, int j)
{
    return provideChunk(i, j);
}

bool ChunkProviderBeta::chunkExists(int i, int j)
{
    (void)i;
    (void)j;
    return true;
}

bool ChunkProviderBeta::saveChunks(bool flag, IProgressUpdate* iprogressupdate)
{
    (void)flag;
    (void)iprogressupdate;
    return true;
}

bool ChunkProviderBeta::unload100OldestChunks()
{
    return false;
}

bool ChunkProviderBeta::canSave()
{
    return true;
}

std::string ChunkProviderBeta::makeString()
{
    return "BetaLevelSource";
}

std::vector<SpawnListEntry*>* ChunkProviderBeta::func_40377_a(EnumCreatureType* type, int i, int j, int k)
{
    (void)j;
    WorldChunkManager* manager = worldObj->getWorldChunkManager();
    BiomeGenBase* biome = manager != nullptr ? manager->getBiomeGenAtChunkCoord(new ChunkCoordIntPair(i >> 4, k >> 4)) : nullptr;
    return biome != nullptr ? &biome->getSpawnableList(type) : nullptr;
}

ChunkPosition* ChunkProviderBeta::func_40376_a(World* world, const std::string& s, int i, int j, int k)
{
    (void)world;
    (void)s;
    (void)i;
    (void)j;
    (void)k;
    return nullptr;
}

} // namespace RevisionEngine
