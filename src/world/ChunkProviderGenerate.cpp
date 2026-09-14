#include "world/ChunkProviderGenerate.h"

#include "world/BiomeGenBase.h"
#include "block/Block.h"
#include "block/BlockSand.h"
#include "world/Chunk.h"
#include "world/ChunkCoordIntPair.h"
#include "world/ChunkPosition.h"
#include "entity/EnumCreatureType.h"
#include "world/MapGenBase.h"
#include "world/MapGenCaves.h"
#include "world/MapGenMineshaft.h"
#include "world/MapGenRavine.h"
#include "world/MapGenStronghold.h"
#include "world/MapGenVillage.h"
#include "world/NoiseGeneratorOctaves.h"
#include "world/SpawnListEntry.h"
#include "world/SpawnerAnimals.h"
#include "world/World.h"
#include "world/WorldChunkManager.h"
#include "world/WorldGenDungeons.h"
#include "world/WorldGenLakes.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cstdint>
#include <string>
#include <vector>

namespace RevisionEngine
{

ChunkProviderGenerate::ChunkProviderGenerate(World* world, std::int64_t l, bool flag) : rand(new RevisionEngine::util::Random(l)), worldObj(world), mapFeaturesEnabled(flag), field_4180_q(nullptr), stoneNoise(new double[256]), caveGenerator(new MapGenCaves()), strongholdGenerator(new MapGenStronghold()), villageGenerator(new MapGenVillage(0)), mineshaftGenerator(new MapGenMineshaft()), ravineGenerator(new MapGenRavine()), biomesForGeneration(nullptr), noise3(nullptr), noise1(nullptr), noise2(nullptr), noise5(nullptr), noise6(nullptr), field_35388_l(nullptr)
{
    (void)unusedIntArray32x32;
    noiseGen1 = new NoiseGeneratorOctaves(*rand, 16);
    noiseGen2 = new NoiseGeneratorOctaves(*rand, 16);
    noiseGen3 = new NoiseGeneratorOctaves(*rand, 8);
    noiseGen4 = new NoiseGeneratorOctaves(*rand, 4);
    noiseGen5 = new NoiseGeneratorOctaves(*rand, 10);
    noiseGen6 = new NoiseGeneratorOctaves(*rand, 16);
    mobSpawnerNoise = new NoiseGeneratorOctaves(*rand, 8);
}

void ChunkProviderGenerate::generateTerrain(int i, int j, std::uint8_t* abyte0)
{
    std::int8_t byte0 = 4;
    int k = worldObj->worldHeight / 8;
    int l = worldObj->seaLevel;
    int i1 = byte0 + 1;
    int j1 = worldObj->worldHeight / 8 + 1;
    int k1 = byte0 + 1;
    biomesForGeneration = worldObj->getWorldChunkManager()->func_35557_b(biomesForGeneration, i * 4 - 2, j * 4 - 2, i1 + 5, k1 + 5);
    field_4180_q = initializeNoiseField(field_4180_q, i * byte0, 0, j * byte0, i1, j1, k1);
    for (int l1 = 0; l1 < byte0; l1++)
    {
        for (int i2 = 0; i2 < byte0; i2++)
        {
            for (int j2 = 0; j2 < k; j2++)
            {
                double d = 0.125;
                double d1 = field_4180_q[((l1 + 0) * k1 + (i2 + 0)) * j1 + (j2 + 0)];
                double d2 = field_4180_q[((l1 + 0) * k1 + (i2 + 1)) * j1 + (j2 + 0)];
                double d3 = field_4180_q[((l1 + 1) * k1 + (i2 + 0)) * j1 + (j2 + 0)];
                double d4 = field_4180_q[((l1 + 1) * k1 + (i2 + 1)) * j1 + (j2 + 0)];
                double d5 = (field_4180_q[((l1 + 0) * k1 + (i2 + 0)) * j1 + (j2 + 1)] - d1) * d;
                double d6 = (field_4180_q[((l1 + 0) * k1 + (i2 + 1)) * j1 + (j2 + 1)] - d2) * d;
                double d7 = (field_4180_q[((l1 + 1) * k1 + (i2 + 0)) * j1 + (j2 + 1)] - d3) * d;
                double d8 = (field_4180_q[((l1 + 1) * k1 + (i2 + 1)) * j1 + (j2 + 1)] - d4) * d;
                for (int k2 = 0; k2 < 8; k2++)
                {
                    double d9 = 0.25;
                    double d10 = d1;
                    double d11 = d2;
                    double d12 = (d3 - d1) * d9;
                    double d13 = (d4 - d2) * d9;
                    for (int l2 = 0; l2 < 4; l2++)
                    {
                        int i3 = (l2 + l1 * 4) << worldObj->xShift | (0 + i2 * 4) << worldObj->heightShift | (j2 * 8 + k2);
                        int j3 = 1 << worldObj->heightShift;
                        i3 -= j3;
                        double d14 = 0.25;
                        double d15 = d10;
                        double d16 = (d11 - d10) * d14;
                        d15 -= d16;
                        for (int k3 = 0; k3 < 4; k3++)
                        {
                            d15 += d16;
                            if (d15 > 0.0)
                            {
                                i3 += j3;
                                abyte0[i3] = static_cast<std::uint8_t>(Block::stone->blockID);
                                continue;
                            }
                            i3 += j3;
                            if (j2 * 8 + k2 < l)
                            {
                                abyte0[i3] = static_cast<std::uint8_t>(Block::waterStill->blockID);
                            }
                            else
                            {
                                abyte0[i3] = 0;
                            }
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

void ChunkProviderGenerate::replaceBlocksForBiome(int i, int j, std::uint8_t* abyte0, BiomeGenBase** abiomegenbase)
{
    int k = worldObj->seaLevel;
    double d = 0.03125;
    stoneNoise = noiseGen4->generateNoiseOctaves(stoneNoise, i * 16, j * 16, 0, 16, 16, 1, d * 2, d * 2, d * 2);
    float* af = worldObj->getWorldChunkManager()->initTemperatureCache(i * 16, j * 16, 16, 16);
    for (int l = 0; l < 16; l++)
    {
        for (int i1 = 0; i1 < 16; i1++)
        {
            float f = af[i1 + l * 16];
            BiomeGenBase* biomegenbase = abiomegenbase[i1 + l * 16];
            int j1 = static_cast<int>(stoneNoise[l + i1 * 16] / 3.0 + 3.0 + rand->nextDouble() * 0.25);
            int k1 = -1;
            std::int8_t byte0 = biomegenbase->topBlock;
            std::int8_t byte1 = biomegenbase->fillerBlock;
            for (int l1 = worldObj->worldMaxY; l1 >= 0; l1--)
            {
                int i2 = (i1 * 16 + l) * worldObj->worldHeight + l1;
                if (l1 <= 0 + rand->nextInt(5))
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
                if (byte2 != static_cast<std::uint8_t>(Block::stone->blockID))
                {
                    continue;
                }
                if (k1 == -1)
                {
                    if (j1 <= 0)
                    {
                        byte0 = 0;
                        byte1 = static_cast<std::int8_t>(Block::stone->blockID);
                    }
                    else if (l1 >= k - 4 && l1 <= k + 1)
                    {
                        byte0 = biomegenbase->topBlock;
                        byte1 = biomegenbase->fillerBlock;
                    }
                    if (l1 < k && byte0 == 0)
                    {
                        if (f < 0.15f)
                        {
                            byte0 = static_cast<std::int8_t>(Block::ice->blockID);
                        }
                        else
                        {
                            byte0 = static_cast<std::int8_t>(Block::waterStill->blockID);
                        }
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
                if (k1 <= 0)
                {
                    continue;
                }
                k1--;
                abyte0[i2] = static_cast<std::uint8_t>(byte1);
                if (k1 == 0 && byte1 == static_cast<std::int8_t>(Block::sand->blockID))
                {
                    k1 = rand->nextInt(4);
                    byte1 = static_cast<std::int8_t>(Block::sandStone->blockID);
                }
            }
        }
    }
}

Chunk* ChunkProviderGenerate::loadChunk(int i, int j)
{
    return provideChunk(i, j);
}

Chunk* ChunkProviderGenerate::provideChunk(int i, int j)
{
    rand->setSeed(static_cast<std::int64_t>(i) * 0x4f9939f508LL + static_cast<std::int64_t>(j) * 0x1ef1565bd5LL);
    std::uint8_t* abyte0 = new std::uint8_t[16 * worldObj->worldHeight * 16]();
    Chunk* chunk = new Chunk(worldObj, abyte0, i, j);
    generateTerrain(i, j, abyte0);
    biomesForGeneration = worldObj->getWorldChunkManager()->loadBlockGeneratorData(biomesForGeneration, i * 16, j * 16, 16, 16);
    replaceBlocksForBiome(i, j, abyte0, biomesForGeneration);
    caveGenerator->generate(this, worldObj, i, j, abyte0);
    ravineGenerator->generate(this, worldObj, i, j, abyte0);
    if (mapFeaturesEnabled)
    {
        mineshaftGenerator->generate(this, worldObj, i, j, abyte0);
        villageGenerator->generate(this, worldObj, i, j, abyte0);
        strongholdGenerator->generate(this, worldObj, i, j, abyte0);
    }
    chunk->generateSkylightMap();
    return chunk;
}

double* ChunkProviderGenerate::initializeNoiseField(double* ad, int i, int j, int k, int l, int i1, int j1)
{
    if (ad == nullptr)
    {
        ad = new double[l * i1 * j1];
    }
    if (field_35388_l == nullptr)
    {
        field_35388_l = new float[25];
        for (int k1 = -2; k1 <= 2; k1++)
        {
            for (int l1 = -2; l1 <= 2; l1++)
            {
                float f = 10.0f / RevisionEngine::util::MathHelper::sqrt_float(static_cast<float>(k1 * k1 + l1 * l1) + 0.2f);
                field_35388_l[k1 + 2 + (l1 + 2) * 5] = f;
            }
        }
    }
    double d = 684.41200000000003;
    double d1 = 684.41200000000003;
    noise5 = noiseGen5->func_4109_a(noise5, i, k, l, j1, 1.121, 1.121, 0.5);
    noise6 = noiseGen6->func_4109_a(noise6, i, k, l, j1, 200.0, 200.0, 0.5);
    noise3 = noiseGen3->generateNoiseOctaves(noise3, i, j, k, l, i1, j1, d / 80.0, d1 / 160.0, d / 80.0);
    noise1 = noiseGen1->generateNoiseOctaves(noise1, i, j, k, l, i1, j1, d, d1, d);
    noise2 = noiseGen2->generateNoiseOctaves(noise2, i, j, k, l, i1, j1, d, d1, d);
    i = 0;
    k = 0;
    int i2 = 0;
    int j2 = 0;
    for (int k2 = 0; k2 < l; k2++)
    {
        for (int l2 = 0; l2 < j1; l2++)
        {
            float f1 = 0.0f;
            float f2 = 0.0f;
            float f3 = 0.0f;
            std::int8_t byte0 = 2;
            BiomeGenBase* biomegenbase = biomesForGeneration[k2 + 2 + (l2 + 2) * (l + 5)];
            for (int i3 = -byte0; i3 <= byte0; i3++)
            {
                for (int j3 = -byte0; j3 <= byte0; j3++)
                {
                    BiomeGenBase* biomegenbase1 = biomesForGeneration[k2 + i3 + 2 + (l2 + j3 + 2) * (l + 5)];
                    float f4 = field_35388_l[i3 + 2 + (j3 + 2) * 5] / (biomegenbase1->minHeight + 2.0f);
                    if (biomegenbase1->minHeight > biomegenbase->minHeight)
                    {
                        f4 /= 2.0f;
                    }
                    f1 += biomegenbase1->maxHeight * f4;
                    f2 += biomegenbase1->minHeight * f4;
                    f3 += f4;
                }
            }

            f1 /= f3;
            f2 /= f3;
            f1 = f1 * 0.9f + 0.1f;
            f2 = (f2 * 4.0f - 1.0f) / 8.0f;
            double d2 = noise6[j2] / 8000.0;
            if (d2 < 0.0)
            {
                d2 = -d2 * 0.29999999999999999;
            }
            d2 = d2 * 3.0 - 2.0;
            if (d2 < 0.0)
            {
                d2 /= 2.0;
                if (d2 < -1.0)
                {
                    d2 = -1.0;
                }
                d2 /= 1.3999999999999999;
                d2 /= 2.0;
            }
            else
            {
                if (d2 > 1.0)
                {
                    d2 = 1.0;
                }
                d2 /= 8.0;
            }
            j2++;
            for (int k3 = 0; k3 < i1; k3++)
            {
                double d3 = f2;
                double d4 = f1;
                d3 += d2 * 0.2;
                d3 = (d3 * static_cast<double>(i1)) / 16.0;
                double d5 = static_cast<double>(i1) / 2.0 + d3 * 4.0;
                double d6 = 0.0;
                double d7 = ((static_cast<double>(k3) - d5) * 12.0 * 128.0) / static_cast<double>(worldObj->worldHeight) / d4;
                if (d7 < 0.0)
                {
                    d7 *= 4.0;
                }
                double d8 = noise1[i2] / 512.0;
                double d9 = noise2[i2] / 512.0;
                double d10 = (noise3[i2] / 10.0 + 1.0) / 2.0;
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
                if (k3 > i1 - 4)
                {
                    double d11 = static_cast<float>(k3 - (i1 - 4)) / 3.0f;
                    d6 = d6 * (1.0 - d11) + -10.0 * d11;
                }
                ad[i2] = d6;
                i2++;
            }
        }
    }

    return ad;
}

bool ChunkProviderGenerate::chunkExists(int i, int j)
{
    (void)i;
    (void)j;
    return true;
}

void ChunkProviderGenerate::populate(IChunkProvider* ichunkprovider, int i, int j)
{
    (void)ichunkprovider;
    BlockSand::fallInstantly = true;
    int k = i * 16;
    int l = j * 16;
    BiomeGenBase* biomegenbase = worldObj->getWorldChunkManager()->getBiomeGenAt(k + 16, l + 16);
    if (biomegenbase == nullptr)
    {
        return;
    }
    rand->setSeed(worldObj->getWorldSeed());
    std::int64_t l1 = (rand->nextLong() / 2L) * 2L + 1L;
    std::int64_t l2 = (rand->nextLong() / 2L) * 2L + 1L;
    rand->setSeed(static_cast<std::int64_t>(i) * l1 + static_cast<std::int64_t>(j) * l2 ^ worldObj->getWorldSeed());
    bool flag = false;
    if (mapFeaturesEnabled)
    {
        mineshaftGenerator->generateStructuresInChunk(worldObj, *rand, i, j);
        flag = villageGenerator->generateStructuresInChunk(worldObj, *rand, i, j);
        strongholdGenerator->generateStructuresInChunk(worldObj, *rand, i, j);
    }
    if (!flag && rand->nextInt(4) == 0)
    {
        int i1 = k + rand->nextInt(16) + 8;
        int j2 = rand->nextInt(worldObj->worldHeight);
        int k3 = l + rand->nextInt(16) + 8;
        (void)(new WorldGenLakes(Block::waterStill->blockID))->generate(worldObj, *rand, i1, j2, k3);
    }
    if (!flag && rand->nextInt(8) == 0)
    {
        int j1 = k + rand->nextInt(16) + 8;
        int k2 = rand->nextInt(rand->nextInt(worldObj->worldHeight - 8) + 8);
        int l3 = l + rand->nextInt(16) + 8;
        if (k2 < worldObj->seaLevel || rand->nextInt(10) == 0)
        {
            (void)(new WorldGenLakes(Block::lavaStill->blockID))->generate(worldObj, *rand, j1, k2, l3);
        }
    }
    for (int k1 = 0; k1 < 8; k1++)
    {
        int i3 = k + rand->nextInt(16) + 8;
        int i4 = rand->nextInt(worldObj->worldHeight);
        int k4 = l + rand->nextInt(16) + 8;
        (void)(new WorldGenDungeons())->generate(worldObj, *rand, i3, i4, k4);
    }

    biomegenbase->func_35477_a(worldObj, *rand, k, l);
    SpawnerAnimals::func_35957_a(worldObj, biomegenbase, k + 8, l + 8, 16, 16, *rand);
    k += 8;
    l += 8;
    for (int i2 = 0; i2 < 16; i2++)
    {
        for (int j3 = 0; j3 < 16; j3++)
        {
            int j4 = worldObj->getPrecipitationHeight(k + i2, l + j3);
            if (worldObj->func_40471_p(i2 + k, j4 - 1, j3 + l))
            {
                worldObj->setBlockWithNotify(i2 + k, j4 - 1, j3 + l, Block::ice->blockID);
            }
            if (worldObj->canSnowAt(i2 + k, j4, j3 + l))
            {
                worldObj->setBlockWithNotify(i2 + k, j4, j3 + l, Block::snow->blockID);
            }
        }
    }

    BlockSand::fallInstantly = false;
}

bool ChunkProviderGenerate::saveChunks(bool flag, IProgressUpdate* iprogressupdate)
{
    (void)flag;
    (void)iprogressupdate;
    return true;
}

bool ChunkProviderGenerate::unload100OldestChunks()
{
    return false;
}

bool ChunkProviderGenerate::canSave()
{
    return true;
}

std::string ChunkProviderGenerate::makeString()
{
    return "RandomLevelSource";
}

std::vector<SpawnListEntry*>* ChunkProviderGenerate::func_40377_a(EnumCreatureType* enumcreaturetype, int i, int j, int k)
{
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

ChunkPosition* ChunkProviderGenerate::func_40376_a(World* world, const std::string& s, int i, int j, int k)
{
    if (s == "Stronghold" && strongholdGenerator != nullptr)
    {
        return strongholdGenerator->func_40484_a(world, i, j, k);
    }
    else
    {
        return nullptr;
    }
}

} // namespace RevisionEngine
