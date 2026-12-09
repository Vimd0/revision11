#include "world/level/chunk/ChunkProviderEnd.h"

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockSand.h"
#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/chunk/ChunkPosition.h"
#include "world/entity/EnumCreatureType.h"
#include "world/level/levelgen/NoiseGeneratorOctaves.h"
#include "world/entity/SpawnListEntry.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cstdint>
#include <string>
#include <vector>

namespace RevisionEngine
{

ChunkProviderEnd::ChunkProviderEnd(World* world, std::int64_t l) : field_40388_a(nullptr), field_40386_b(nullptr), endRNG(new RevisionEngine::util::Random(l)), field_40393_j(nullptr), field_40394_k(nullptr), field_40391_l(nullptr), endWorld(world), densities(nullptr), biomesForGeneration(nullptr), field_40387_c(nullptr), field_40384_d(nullptr), field_40385_e(nullptr), field_40382_f(nullptr), field_40383_g(nullptr)
{
    (void)field_40395_h;
    field_40393_j = new NoiseGeneratorOctaves(*endRNG, 16);
    field_40394_k = new NoiseGeneratorOctaves(*endRNG, 16);
    field_40391_l = new NoiseGeneratorOctaves(*endRNG, 8);
    field_40388_a = new NoiseGeneratorOctaves(*endRNG, 10);
    field_40386_b = new NoiseGeneratorOctaves(*endRNG, 16);
}

ChunkProviderEnd::~ChunkProviderEnd()
{
    delete field_40393_j;
    delete field_40394_k;
    delete field_40391_l;
    delete field_40388_a;
    delete field_40386_b;
    delete endRNG;
}

void ChunkProviderEnd::func_40380_a(int i, int j, std::uint8_t* abyte0, BiomeGenBase** abiomegenbase)
{
    (void)abiomegenbase;
    std::int8_t byte0 = 2;
    int k = byte0 + 1;
    int l = endWorld->worldHeight / 4 + 1;
    int i1 = byte0 + 1;
    densities = func_40379_a(densities, i * byte0, 0, j * byte0, k, l, i1);
    for (int j1 = 0; j1 < byte0; j1++)
    {
        for (int k1 = 0; k1 < byte0; k1++)
        {
            for (int l1 = 0; l1 < endWorld->worldHeight / 4; l1++)
            {
                double d = 0.25;
                double d1 = densities[((j1 + 0) * i1 + (k1 + 0)) * l + (l1 + 0)];
                double d2 = densities[((j1 + 0) * i1 + (k1 + 1)) * l + (l1 + 0)];
                double d3 = densities[((j1 + 1) * i1 + (k1 + 0)) * l + (l1 + 0)];
                double d4 = densities[((j1 + 1) * i1 + (k1 + 1)) * l + (l1 + 0)];
                double d5 = (densities[((j1 + 0) * i1 + (k1 + 0)) * l + (l1 + 1)] - d1) * d;
                double d6 = (densities[((j1 + 0) * i1 + (k1 + 1)) * l + (l1 + 1)] - d2) * d;
                double d7 = (densities[((j1 + 1) * i1 + (k1 + 0)) * l + (l1 + 1)] - d3) * d;
                double d8 = (densities[((j1 + 1) * i1 + (k1 + 1)) * l + (l1 + 1)] - d4) * d;
                for (int i2 = 0; i2 < 4; i2++)
                {
                    double d9 = 0.125;
                    double d10 = d1;
                    double d11 = d2;
                    double d12 = (d3 - d1) * d9;
                    double d13 = (d4 - d2) * d9;
                    for (int j2 = 0; j2 < 8; j2++)
                    {
                        int k2 = (j2 + j1 * 8) << endWorld->xShift | (0 + k1 * 8) << endWorld->heightShift | (l1 * 4 + i2);
                        int l2 = 1 << endWorld->heightShift;
                        double d14 = 0.125;
                        double d15 = d10;
                        double d16 = (d11 - d10) * d14;
                        for (int i3 = 0; i3 < 8; i3++)
                        {
                            int j3 = 0;
                            if (d15 > 0.0)
                            {
                                j3 = Block::whiteStone->blockID;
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

void ChunkProviderEnd::func_40381_b(int i, int j, std::uint8_t* abyte0, BiomeGenBase** abiomegenbase)
{
    (void)i;
    (void)j;
    (void)abiomegenbase;
    for (int k = 0; k < 16; k++)
    {
        for (int l = 0; l < 16; l++)
        {
            int i1 = 1;
            int j1 = -1;
            std::int8_t byte0 = static_cast<std::int8_t>(Block::whiteStone->blockID);
            std::int8_t byte1 = static_cast<std::int8_t>(Block::whiteStone->blockID);
            for (int k1 = endWorld->worldMaxY; k1 >= 0; k1--)
            {
                int l1 = (l * 16 + k) * endWorld->worldHeight + k1;
                std::uint8_t byte2 = abyte0[l1];
                if (byte2 == 0)
                {
                    j1 = -1;
                    continue;
                }
                if (byte2 != static_cast<std::uint8_t>(Block::stone->blockID))
                {
                    continue;
                }
                if (j1 == -1)
                {
                    if (i1 <= 0)
                    {
                        byte0 = 0;
                        byte1 = static_cast<std::int8_t>(Block::whiteStone->blockID);
                    }
                    j1 = i1;
                    if (k1 >= 0)
                    {
                        abyte0[l1] = static_cast<std::uint8_t>(byte0);
                    }
                    else
                    {
                        abyte0[l1] = static_cast<std::uint8_t>(byte1);
                    }
                    continue;
                }
                if (j1 > 0)
                {
                    j1--;
                    abyte0[l1] = static_cast<std::uint8_t>(byte1);
                }
            }
        }
    }
}

Chunk* ChunkProviderEnd::loadChunk(int i, int j)
{
    return provideChunk(i, j);
}

Chunk* ChunkProviderEnd::provideChunk(int i, int j)
{
    endRNG->setSeed(static_cast<std::int64_t>(i) * 0x4f9939f508LL + static_cast<std::int64_t>(j) * 0x1ef1565bd5LL);
    std::uint8_t* abyte0 = new std::uint8_t[16 * endWorld->worldHeight * 16]();
    Chunk* chunk = new Chunk(endWorld, abyte0, i, j);
    biomesForGeneration = endWorld->getWorldChunkManager()->loadBlockGeneratorData(biomesForGeneration, i * 16, j * 16, 16, 16);
    func_40380_a(i, j, abyte0, biomesForGeneration);
    func_40381_b(i, j, abyte0, biomesForGeneration);
    chunk->generateSkylightMap();
    return chunk;
}

double* ChunkProviderEnd::func_40379_a(double* ad, int i, int j, int k, int l, int i1, int j1)
{
    if (ad == nullptr)
    {
        ad = new double[l * i1 * j1];
    }
    double d = 684.41200000000003;
    double d1 = 684.41200000000003;
    field_40382_f = field_40388_a->func_4109_a(field_40382_f, i, k, l, j1, 1.121, 1.121, 0.5);
    field_40383_g = field_40386_b->func_4109_a(field_40383_g, i, k, l, j1, 200.0, 200.0, 0.5);
    d *= 2.0;
    field_40387_c = field_40391_l->generateNoiseOctaves(field_40387_c, i, j, k, l, i1, j1, d / 80.0, d1 / 160.0, d / 80.0);
    field_40384_d = field_40393_j->generateNoiseOctaves(field_40384_d, i, j, k, l, i1, j1, d, d1, d);
    field_40385_e = field_40394_k->generateNoiseOctaves(field_40385_e, i, j, k, l, i1, j1, d, d1, d);
    int k1 = 0;
    int l1 = 0;
    for (int i2 = 0; i2 < l; i2++)
    {
        for (int j2 = 0; j2 < j1; j2++)
        {
            double d2 = (field_40382_f[l1] + 256.0) / 512.0;
            if (d2 > 1.0)
            {
                d2 = 1.0;
            }
            double d3 = field_40383_g[l1] / 8000.0;
            if (d3 < 0.0)
            {
                d3 = -d3 * 0.29999999999999999;
            }
            d3 = d3 * 3.0 - 2.0;
            float f = static_cast<float>((i2 + i) - 0) / 1.0f;
            float f1 = static_cast<float>((j2 + k) - 0) / 1.0f;
            float f2 = 100.0f - RevisionEngine::util::MathHelper::sqrt_float(f * f + f1 * f1) * 8.0f;
            if (f2 > 80.0f)
            {
                f2 = 80.0f;
            }
            if (f2 < -100.0f)
            {
                f2 = -100.0f;
            }
            if (d3 > 1.0)
            {
                d3 = 1.0;
            }
            d3 /= 8.0;
            d3 = 0.0;
            if (d2 < 0.0)
            {
                d2 = 0.0;
            }
            d2 += 0.5;
            d3 = (d3 * static_cast<double>(i1)) / 16.0;
            l1++;
            double d4 = static_cast<double>(i1) / 2.0;
            for (int k2 = 0; k2 < i1; k2++)
            {
                double d5 = 0.0;
                double d6 = ((static_cast<double>(k2) - d4) * 8.0) / d2;
                if (d6 < 0.0)
                {
                    d6 *= -1.0;
                }
                double d7 = field_40384_d[k1] / 512.0;
                double d8 = field_40385_e[k1] / 512.0;
                double d9 = (field_40387_c[k1] / 10.0 + 1.0) / 2.0;
                if (d9 < 0.0)
                {
                    d5 = d7;
                }
                else if (d9 > 1.0)
                {
                    d5 = d8;
                }
                else
                {
                    d5 = d7 + (d8 - d7) * d9;
                }
                d5 -= 8.0;
                d5 += f2;
                int l2 = 2;
                if (k2 > i1 / 2 - l2)
                {
                    double d10 = static_cast<float>(k2 - (i1 / 2 - l2)) / 64.0f;
                    if (d10 < 0.0)
                    {
                        d10 = 0.0;
                    }
                    if (d10 > 1.0)
                    {
                        d10 = 1.0;
                    }
                    d5 = d5 * (1.0 - d10) + -3000.0 * d10;
                }
                l2 = 8;
                if (k2 < l2)
                {
                    double d11 = static_cast<float>(l2 - k2) / (static_cast<float>(l2) - 1.0f);
                    d5 = d5 * (1.0 - d11) + -30.0 * d11;
                }
                ad[k1] = d5;
                k1++;
            }
        }
    }

    return ad;
}

bool ChunkProviderEnd::chunkExists(int i, int j)
{
    (void)i;
    (void)j;
    return true;
}

void ChunkProviderEnd::populate(IChunkProvider* ichunkprovider, int i, int j)
{
    (void)ichunkprovider;
    BlockSand::fallInstantly = true;
    int k = i * 16;
    int l = j * 16;
    BiomeGenBase* biomegenbase = endWorld->getWorldChunkManager()->getBiomeGenAt(k + 16, l + 16);
    biomegenbase->func_35477_a(endWorld, *endWorld->rand, k, l);
    BlockSand::fallInstantly = false;
}

bool ChunkProviderEnd::saveChunks(bool flag, IProgressUpdate* iprogressupdate)
{
    (void)flag;
    (void)iprogressupdate;
    return true;
}

bool ChunkProviderEnd::unload100OldestChunks()
{
    return false;
}

bool ChunkProviderEnd::canSave()
{
    return true;
}

std::string ChunkProviderEnd::makeString()
{
    return "RandomLevelSource";
}

std::vector<SpawnListEntry*>* ChunkProviderEnd::func_40377_a(EnumCreatureType* enumcreaturetype, int i, int j, int k)
{
    (void)j;
    WorldChunkManager* worldchunkmanager = endWorld->getWorldChunkManager();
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

ChunkPosition* ChunkProviderEnd::func_40376_a(World* world, const std::string& s, int i, int j, int k)
{
    (void)world;
    (void)s;
    (void)i;
    (void)j;
    (void)k;
    return nullptr;
}

} // namespace RevisionEngine
