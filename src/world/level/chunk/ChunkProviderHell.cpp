#include "world/level/chunk/ChunkProviderHell.h"

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockFlower.h"
#include "world/level/block/BlockSand.h"
#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/EmptyChunk.h"
#include "world/entity/EnumCreatureType.h"
#include "world/level/levelgen/MapGenBase.h"
#include "world/level/levelgen/MapGenCavesHell.h"
#include "world/level/levelgen/structure/MapGenNetherBridge.h"
#include "world/level/levelgen/NoiseGeneratorOctaves.h"
#include "world/entity/SpawnListEntry.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "world/level/WorldInfo.h"
#include "world/level/levelgen/feature/WorldGenFire.h"
#include "world/level/levelgen/feature/WorldGenFlowers.h"
#include "world/level/levelgen/feature/WorldGenGlowStone1.h"
#include "world/level/levelgen/feature/WorldGenGlowStone2.h"
#include "world/level/levelgen/feature/WorldGenHellLava.h"
#include "util/Random.h"

#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace RevisionEngine
{

ChunkProviderHell::ChunkProviderHell(World* world, std::int64_t l) : m_XZSize(0), flatNether(false), betaNether(false), hellRNG(new RevisionEngine::util::Random(l)), field_4169_i(nullptr), field_4168_j(nullptr), field_4167_k(nullptr), field_4166_l(nullptr), field_4165_m(nullptr), worldObj(world), field_4163_o(nullptr), field_4162_p(new double[256]), gravelNoise(new double[256]), field_4160_r(new double[256]), netherCaveGenerator(new MapGenCavesHell()), field_4175_c(nullptr), field_4174_d(nullptr), field_4173_e(nullptr), field_4172_f(nullptr), field_4171_g(nullptr)
{
    flatNether = world->getWorldInfo()->func_46133_t() == EnumWorldType::FLAT;
    betaNether = world->getWorldInfo()->func_46133_t() == EnumWorldType::BETA;
    if (world->getWorldInfo()->getWorldSize() == EnumWorldSize::CONSOLE)
    {
        // Console Nether: 864 / 3 = 288 blocks (18 chunks) with bedrock walls.
        m_XZSize = CONSOLE_HELL_CHUNKS;
    }
    else if (world->getWorldInfo()->getWorldSize() == EnumWorldSize::POCKET)
    {
        m_XZSize = POCKET_WORLD_CHUNKS;
    }
    genNetherBridge = new MapGenNetherBridge();
    field_4169_i = new NoiseGeneratorOctaves(*hellRNG, 16);
    field_4168_j = new NoiseGeneratorOctaves(*hellRNG, 16);
    field_4167_k = new NoiseGeneratorOctaves(*hellRNG, 8);
    field_4166_l = new NoiseGeneratorOctaves(*hellRNG, 4);
    field_4165_m = new NoiseGeneratorOctaves(*hellRNG, 4);
    field_4177_a = new NoiseGeneratorOctaves(*hellRNG, 10);
    field_4176_b = new NoiseGeneratorOctaves(*hellRNG, 16);
}

bool ChunkProviderHell::isBedrockWall(int chunkX, int chunkZ, int localX, int localZ)
{
    // The thickness of the wall is redrawn from the surface RNG for every Y level,
    // so the face is ragged vertically as well as along its length and
    // every side of the map gets its own pattern. The X walls thicken along
    // local X, and the Z walls along local Z, so all four sides face inward.
    if (m_XZSize <= 0)
    {
        return false;
    }
    const int half = m_XZSize / 2;
    bool blockSet = false;
    if (chunkX <= -half)
    {
        if (localX - hellRNG->nextInt(4) <= 0 || chunkX < -half)
        {
            blockSet = true;
        }
    }
    if (chunkZ <= -half)
    {
        if (localZ - hellRNG->nextInt(4) <= 0 || chunkZ < -half)
        {
            blockSet = true;
        }
    }
    if (chunkX >= half - 1)
    {
        if (localX + hellRNG->nextInt(4) >= 15 || chunkX > half)
        {
            blockSet = true;
        }
    }
    if (chunkZ >= half - 1)
    {
        if (localZ + hellRNG->nextInt(4) >= 15 || chunkZ > half)
        {
            blockSet = true;
        }
    }
    return blockSet;
}

void ChunkProviderHell::generateNetherTerrain(int i, int j, std::uint8_t* abyte0)
{
    std::int8_t byte0 = 4;
    std::int8_t byte1 = 32;
    int k = byte0 + 1;
    int l = worldObj->worldHeight / 8 + 1;
    int i1 = byte0 + 1;
    field_4163_o = func_4057_a(field_4163_o, i * byte0, 0, j * byte0, k, l, i1);
    for (int j1 = 0; j1 < byte0; j1++)
    {
        for (int k1 = 0; k1 < byte0; k1++)
        {
            for (int l1 = 0; l1 < worldObj->worldHeight / 8; l1++)
            {
                double d = 0.125;
                double d1 = field_4163_o[((j1 + 0) * i1 + (k1 + 0)) * l + (l1 + 0)];
                double d2 = field_4163_o[((j1 + 0) * i1 + (k1 + 1)) * l + (l1 + 0)];
                double d3 = field_4163_o[((j1 + 1) * i1 + (k1 + 0)) * l + (l1 + 0)];
                double d4 = field_4163_o[((j1 + 1) * i1 + (k1 + 1)) * l + (l1 + 0)];
                double d5 = (field_4163_o[((j1 + 0) * i1 + (k1 + 0)) * l + (l1 + 1)] - d1) * d;
                double d6 = (field_4163_o[((j1 + 0) * i1 + (k1 + 1)) * l + (l1 + 1)] - d2) * d;
                double d7 = (field_4163_o[((j1 + 1) * i1 + (k1 + 0)) * l + (l1 + 1)] - d3) * d;
                double d8 = (field_4163_o[((j1 + 1) * i1 + (k1 + 1)) * l + (l1 + 1)] - d4) * d;
                for (int i2 = 0; i2 < 8; i2++)
                {
                    double d9 = 0.25;
                    double d10 = d1;
                    double d11 = d2;
                    double d12 = (d3 - d1) * d9;
                    double d13 = (d4 - d2) * d9;
                    for (int j2 = 0; j2 < 4; j2++)
                    {
                        int k2 = (j2 + j1 * 4) << worldObj->xShift | (0 + k1 * 4) << worldObj->heightShift | l1 * 8 + i2;
                        int l2 = 1 << worldObj->heightShift;
                        double d14 = 0.25;
                        double d15 = d10;
                        double d16 = (d11 - d10) * d14;
                        for (int i3 = 0; i3 < 4; i3++)
                        {
                            int j3 = 0;
                            if (l1 * 8 + i2 < byte1)
                            {
                                j3 = Block::lavaStill->blockID;
                            }
                            if (d15 > 0.0)
                            {
                                j3 = Block::netherrack->blockID;
                            }
                            abyte0[k2] = static_cast<std::uint8_t>(j3);
                            k2 += l2;
                            d15 += d16;
                        }
                        d10 += d12;
                        d11 += d13;
                    }
                    d1 += d5;
                    d2 += d6;
                    d3 += d7;
                    d4 += d8;
                }
            }
        }
    }
}

void ChunkProviderHell::func_4058_b(int i, int j, std::uint8_t* abyte0)
{
    int k = worldObj->worldHeight - 64;
    double d = 0.03125;
    field_4162_p = field_4166_l->generateNoiseOctaves(field_4162_p, i * 16, j * 16, 0, 16, 16, 1, d, d, 1.0);
    gravelNoise = field_4166_l->generateNoiseOctaves(gravelNoise, i * 16, 109, j * 16, 16, 1, 16, d, 1.0, d);
    field_4160_r = field_4165_m->generateNoiseOctaves(field_4160_r, i * 16, j * 16, 0, 16, 16, 1, d * 2, d * 2, d * 2);
    for (int l = 0; l < 16; l++)
    {
        for (int i1 = 0; i1 < 16; i1++)
        {
            bool flag = field_4162_p[l + i1 * 16] + hellRNG->nextDouble() * 0.2 > 0.0;
            bool flag1 = gravelNoise[l + i1 * 16] + hellRNG->nextDouble() * 0.2 > 0.0;
            int j1 = static_cast<int>(field_4160_r[l + i1 * 16] / 3.0 + 3.0 + hellRNG->nextDouble() * 0.25);
            int k1 = -1;
            std::int8_t byte0 = static_cast<std::int8_t>(Block::netherrack->blockID);
            std::int8_t byte1 = static_cast<std::int8_t>(Block::netherrack->blockID);
            for (int l1 = worldObj->worldMaxY; l1 >= 0; l1--)
            {
                int i2 = (i1 * 16 + l) * worldObj->worldHeight + l1;

                // Console builds a jagged bedrock wall around the finite Nether
                // The surface pass runs with i1 as local X and l as local Z.
                if (worldObj->getWorldInfo()->getWorldSize() == EnumWorldSize::CONSOLE &&
                    isBedrockWall(i, j, i1, l))
                {
                    abyte0[i2] = static_cast<std::uint8_t>(Block::bedrock->blockID);
                    continue;
                }

                // Console uses one short-circuiting test:
                // the floor draw is only made when the ceiling test failed.
                if (l1 >= worldObj->worldMaxY - hellRNG->nextInt(5) || l1 <= 0 + hellRNG->nextInt(5))
                {
                    abyte0[i2] = static_cast<std::uint8_t>(Block::bedrock->blockID);
                    continue;
                }
                std::uint8_t byte2 = abyte0[i2];
                if (byte2 == 0)
                {
                    k1 = -1;
                    continue;
                }
                if (byte2 != static_cast<std::uint8_t>(Block::netherrack->blockID))
                {
                    continue;
                }
                if (k1 == -1)
                {
                    if (j1 <= 0)
                    {
                        byte0 = 0;
                        byte1 = static_cast<std::int8_t>(Block::netherrack->blockID);
                    }
                    else if (l1 >= k - 4 && l1 <= k + 1)
                    {
                        byte0 = static_cast<std::int8_t>(Block::netherrack->blockID);
                        byte1 = static_cast<std::int8_t>(Block::netherrack->blockID);
                        if (flag1)
                        {
                            byte0 = static_cast<std::int8_t>(Block::gravel->blockID);
                        }
                        if (flag)
                        {
                            byte0 = static_cast<std::int8_t>(Block::slowSand->blockID);
                        }
                        if (flag)
                        {
                            byte1 = static_cast<std::int8_t>(Block::slowSand->blockID);
                        }
                    }
                    if (l1 < k && byte0 == 0)
                    {
                        byte0 = static_cast<std::int8_t>(Block::lavaStill->blockID);
                    }
                    k1 = j1;
                    if (l1 >= k - 1)
                    {
                        abyte0[i2] = static_cast<std::uint8_t>(byte0);
                    }
                    else
                    {
                        abyte0[i2] = static_cast<std::uint8_t>(byte1);
                    }
                    continue;
                }
                if (k1 > 0)
                {
                    k1--;
                    abyte0[i2] = static_cast<std::uint8_t>(byte1);
                }
            }
        }
    }
}

double* ChunkProviderHell::func_4057_a(double* ad, int i, int j, int k, int l, int i1, int j1)
{
    if (ad == nullptr)
    {
        ad = new double[l * i1 * j1];
    }
    double d = 684.41200000000003;
    double d1 = 2053.2359999999999;
    field_4171_g = field_4177_a->generateNoiseOctaves(field_4171_g, i, j, k, l, 1, j1, 1.0, 0.0, 1.0);
    field_4172_f = field_4176_b->generateNoiseOctaves(field_4172_f, i, j, k, l, 1, j1, 100.0, 0.0, 100.0);
    field_4175_c = field_4167_k->generateNoiseOctaves(field_4175_c, i, j, k, l, i1, j1, d / 80.0, d1 / 60.0, d / 80.0);
    field_4174_d = field_4169_i->generateNoiseOctaves(field_4174_d, i, j, k, l, i1, j1, d, d1, d);
    field_4173_e = field_4168_j->generateNoiseOctaves(field_4173_e, i, j, k, l, i1, j1, d, d1, d);
    int k1 = 0;
    int l1 = 0;
    double* ad1 = new double[i1];
    for (int i2 = 0; i2 < i1; i2++)
    {
        ad1[i2] = std::cos(static_cast<double>(i2) * 3.1415926535897931 * 6.0 / static_cast<double>(i1)) * 2.0;
        double d2 = i2;
        if (i2 > i1 / 2)
        {
            d2 = i1 - 1 - i2;
        }
        if (d2 < 4.0)
        {
            d2 = 4.0 - d2;
            ad1[i2] -= d2 * d2 * d2 * 10.0;
        }
    }

    for (int j2 = 0; j2 < l; j2++)
    {
        for (int k2 = 0; k2 < j1; k2++)
        {
            double d3 = (field_4171_g[l1] + 256.0) / 512.0;
            if (d3 > 1.0)
            {
                d3 = 1.0;
            }
            double d4 = 0.0;
            double d5 = field_4172_f[l1] / 8000.0;
            if (d5 < 0.0)
            {
                d5 = -d5;
            }
            d5 = d5 * 3.0 - 3.0;
            if (d5 < 0.0)
            {
                d5 /= 2.0;
                if (d5 < -1.0)
                {
                    d5 = -1.0;
                }
                d5 /= 1.3999999999999999;
                d5 /= 2.0;
                d3 = 0.0;
            }
            else
            {
                if (d5 > 1.0)
                {
                    d5 = 1.0;
                }
                d5 /= 6.0;
            }
            d3 += 0.5;
            d5 = d5 * i1 / 16.0;
            l1++;
            for (int l2 = 0; l2 < i1; l2++)
            {
                double d6 = 0.0;
                double d7 = ad1[l2];
                double d8 = field_4174_d[k1] / 512.0;
                double d9 = field_4173_e[k1] / 512.0;
                double d10 = (field_4175_c[k1] / 10.0 + 1.0) / 2.0;
                if (d10 < 0.0)
                {
                    d6 = d8;
                }
                else if (d10 > 1.0)
                {
                    d6 = d9;
                }
                else
                {
                    d6 = d8 + (d9 - d8) * d10;
                }
                d6 -= d7;
                if (l2 > i1 - 4)
                {
                    double d11 = static_cast<float>(l2 - (i1 - 4)) / 3.0f;
                    d6 = d6 * (1.0 - d11) + -10.0 * d11;
                }
                if (static_cast<double>(l2) < d4)
                {
                    double d12 = (d4 - static_cast<double>(l2)) / 4.0;
                    if (d12 < 0.0)
                    {
                        d12 = 0.0;
                    }
                    if (d12 > 1.0)
                    {
                        d12 = 1.0;
                    }
                    d6 = d6 * (1.0 - d12) + -10.0 * d12;
                }
                ad[k1] = d6;
                k1++;
            }
        }
    }

    delete[] ad1;
    return ad;
}

Chunk* ChunkProviderHell::loadChunk(int i, int j)
{
    return provideChunk(i, j);
}

Chunk* ChunkProviderHell::provideChunk(int i, int j)
{
    if (m_XZSize > 0)
    {
        const EnumWorldSize size = worldObj->getWorldInfo()->getWorldSize();
        const int minChunk = enumWorldSizeMinChunk(size, m_XZSize);
        const int maxChunk = enumWorldSizeMaxChunk(size, m_XZSize);
        if (i < minChunk || i >= maxChunk || j < minChunk || j >= maxChunk)
        {
            // Outside the finite Nether the console edition hands out empty
            // chunks; there is no endless hell terrain behind the walls.
            return new EmptyChunk(worldObj, i, j);
        }
    }
    hellRNG->setSeed(static_cast<std::int64_t>(i) * 341873128712LL + static_cast<std::int64_t>(j) * 132897987541LL);
    std::uint8_t* abyte0 = new std::uint8_t[16 * worldObj->worldHeight * 16]();
    if (flatNether)
    {
        // Generate the Nether shell, then place the Nether fortress so the
        // flat dimension still has its landmark structure.
        generateFlatNether(i, j, abyte0);
        if (!betaNether)
        {
            genNetherBridge->generate(this, worldObj, i, j, abyte0);
        }
    }
    else
    {
        generateNetherTerrain(i, j, abyte0);
        func_4058_b(i, j, abyte0);
        netherCaveGenerator->generate(this, worldObj, i, j, abyte0);
        if (!betaNether)
        {
            genNetherBridge->generate(this, worldObj, i, j, abyte0);
        }
    }
    return new Chunk(worldObj, abyte0, i, j);
}

void ChunkProviderHell::generateFlatNether(int i, int j, std::uint8_t* abyte0)
{
    const int height = worldObj->worldHeight;
    const int ceiling = height - 7;
    const bool console = worldObj->getWorldInfo()->getWorldSize() == EnumWorldSize::CONSOLE;
    for (int x = 0; x < 16; x++)
    {
        for (int z = 0; z < 16; z++)
        {
            // Netherrack shell, the space between it stays open.
            for (int y = 0; y < height; y++)
            {
                if (y <= 6 || y >= ceiling)
                {
                    abyte0[(z * 16 + x) * height + y] = static_cast<std::uint8_t>(Block::netherrack->blockID);
                }
            }

            // The wall test runs per block in the y loop (with its own RNG draws),
            // exactly like the console, which is what gives the wall its jagged edge.
            for (int y = height - 1; y >= 0; y--)
            {
                const int offs = (z * 16 + x) * height + y;
                if (console && isBedrockWall(i, j, z, x))
                {
                    abyte0[offs] = static_cast<std::uint8_t>(Block::bedrock->blockID);
                    continue;
                }

                // Use an else-if here (top first).
                if (y >= height - 1 - hellRNG->nextInt(5))
                {
                    abyte0[offs] = static_cast<std::uint8_t>(Block::bedrock->blockID);
                }
                else if (y <= 0 + hellRNG->nextInt(5))
                {
                    abyte0[offs] = static_cast<std::uint8_t>(Block::bedrock->blockID);
                }
            }
        }
    }
}

void ChunkProviderHell::decorateFlatNether(int i, int j)
{
    // Fire and glowstone only, no caves or fortresses.
    BlockSand::fallInstantly = true;
    hellRNG->setSeed(worldObj->getWorldSeed());
    const std::int64_t xScale = (hellRNG->nextLong() / 2L) * 2L + 1L;
    const std::int64_t zScale = (hellRNG->nextLong() / 2L) * 2L + 1L;
    hellRNG->setSeed((static_cast<std::int64_t>(i) * xScale + static_cast<std::int64_t>(j) * zScale) ^ worldObj->getWorldSeed());
    const int xo = i * 16;
    const int zo = j * 16;

    int count = hellRNG->nextInt(hellRNG->nextInt(10) + 1) + 1;
    for (int n = 0; n < count; n++)
    {
        const int x = xo + hellRNG->nextInt(16) + 8;
        const int y = hellRNG->nextInt(worldObj->worldHeight - 8) + 4;
        const int z = zo + hellRNG->nextInt(16) + 8;
        (void)(new WorldGenFire())->generate(worldObj, *hellRNG, x, y, z);
    }

    count = hellRNG->nextInt(hellRNG->nextInt(10) + 1);
    for (int n = 0; n < count; n++)
    {
        const int x = xo + hellRNG->nextInt(16) + 8;
        const int y = hellRNG->nextInt(worldObj->worldHeight - 8) + 4;
        const int z = zo + hellRNG->nextInt(16) + 8;
        (void)(new WorldGenGlowStone1())->generate(worldObj, *hellRNG, x, y, z);
    }

    BlockSand::fallInstantly = false;
}

bool ChunkProviderHell::chunkExists(int i, int j)
{
    (void)i;
    (void)j;
    return true;
}

void ChunkProviderHell::populate(IChunkProvider* ichunkprovider, int i, int j)
{
    (void)ichunkprovider;
    if (m_XZSize > 0)
    {
        const EnumWorldSize size = worldObj->getWorldInfo()->getWorldSize();
        const int minChunk = enumWorldSizeMinChunk(size, m_XZSize);
        const int maxChunk = enumWorldSizeMaxChunk(size, m_XZSize);
        if (i < minChunk || i >= maxChunk || j < minChunk || j >= maxChunk)
        {
            return;
        }
    }
    if (flatNether)
    {
        BlockSand::fallInstantly = true;
        decorateFlatNether(i, j);
        if (!betaNether)
        {
            genNetherBridge->generateStructuresInChunk(worldObj, *hellRNG, i, j);
        }
        BlockSand::fallInstantly = false;
        return;
    }
    BlockSand::fallInstantly = true;
    int k = i * 16;
    int l = j * 16;
    if (!betaNether)
    {
        genNetherBridge->generateStructuresInChunk(worldObj, *hellRNG, i, j);
    }
    for (int i1 = 0; i1 < 8; i1++)
    {
        int k1 = k + hellRNG->nextInt(16) + 8;
        int i2 = hellRNG->nextInt(worldObj->worldHeight - 8) + 4;
        int j2 = l + hellRNG->nextInt(16) + 8;
        (void)(new WorldGenHellLava(Block::lavaMoving->blockID))->generate(worldObj, *hellRNG, k1, i2, j2);
    }

    int k2 = hellRNG->nextInt(hellRNG->nextInt(10) + 1) + 1;
    for (int l1 = 0; l1 < k2; l1++)
    {
        int i3 = k + hellRNG->nextInt(16) + 8;
        int j3 = hellRNG->nextInt(worldObj->worldHeight - 8) + 4;
        int k3 = l + hellRNG->nextInt(16) + 8;
        (void)(new WorldGenFire())->generate(worldObj, *hellRNG, i3, j3, k3);
    }

    k2 = hellRNG->nextInt(hellRNG->nextInt(10) + 1);
    for (int j1 = 0; j1 < k2; j1++)
    {
        int l2 = k + hellRNG->nextInt(16) + 8;
        int i4 = hellRNG->nextInt(worldObj->worldHeight - 8) + 4;
        int j4 = l + hellRNG->nextInt(16) + 8;
        (void)(new WorldGenGlowStone1())->generate(worldObj, *hellRNG, l2, i4, j4);
    }

    for (int k4 = 0; k4 < 10; k4++)
    {
        int l3 = k + hellRNG->nextInt(16) + 8;
        int i5 = hellRNG->nextInt(worldObj->worldHeight);
        int j5 = l + hellRNG->nextInt(16) + 8;
        (void)(new WorldGenGlowStone2())->generate(worldObj, *hellRNG, l3, i5, j5);
    }

    if (hellRNG->nextInt(1) == 0)
    {
        int i6 = k + hellRNG->nextInt(16) + 8;
        int j6 = hellRNG->nextInt(worldObj->worldHeight);
        int k5 = l + hellRNG->nextInt(16) + 8;
        (void)(new WorldGenFlowers(Block::mushroomBrown->blockID))->generate(worldObj, *hellRNG, i6, j6, k5);
    }

    if (hellRNG->nextInt(1) == 0)
    {
        int l4 = k + hellRNG->nextInt(16) + 8;
        int i7 = hellRNG->nextInt(worldObj->worldHeight);
        int j7 = l + hellRNG->nextInt(16) + 8;
        (void)(new WorldGenFlowers(Block::mushroomRed->blockID))->generate(worldObj, *hellRNG, l4, i7, j7);
    }

    BlockSand::fallInstantly = false;
}

bool ChunkProviderHell::saveChunks(bool flag, IProgressUpdate* iprogressupdate)
{
    (void)flag;
    (void)iprogressupdate;
    return true;
}

bool ChunkProviderHell::unload100OldestChunks()
{
    return false;
}

bool ChunkProviderHell::canSave()
{
    return true;
}

std::string ChunkProviderHell::makeString()
{
    return "HellRandomLevelSource";
}

std::vector<SpawnListEntry*>* ChunkProviderHell::func_40377_a(EnumCreatureType* enumcreaturetype, int i, int j, int k)
{
    if (enumcreaturetype == EnumCreatureType::monster && !betaNether && genNetherBridge->func_40483_a(i, j, k))
    {
        return &genNetherBridge->func_40485_b();
    }
    (void)j;
    WorldChunkManager* worldchunkmanager = worldObj->getWorldChunkManager();
    if (worldchunkmanager == nullptr)
    {
        return nullptr;
    }
    BiomeGenBase* biomegenbase = worldchunkmanager->getBiomeGenAtChunkCoord(new ChunkCoordIntPair(i >> 4, k >> 4));
    if (biomegenbase == nullptr)
    {
        return nullptr;
    }
    return &biomegenbase->getSpawnableList(enumcreaturetype);
}

ChunkPosition* ChunkProviderHell::func_40376_a(World* world, const std::string& s, int i, int j, int k)
{
    (void)world;
    (void)s;
    (void)i;
    (void)j;
    (void)k;
    return nullptr;
}

} // namespace RevisionEngine
