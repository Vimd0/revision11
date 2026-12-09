#include "world/level/levelgen/MapGenCaves.h"

#include <cstdint>

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/block/Block.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

MapGenCaves::MapGenCaves() : MapGenBase()
{
}

void MapGenCaves::generateLargeCaveNode(std::int64_t l, int i, int j, std::uint8_t* abyte0, double d, double d1, double d2)
{
    generateCaveNode(l, i, j, abyte0, d, d1, d2, 1.0f + rand.nextFloat() * 6.0f, 0.0f, 0.0f, -1, -1, 0.5);
}

void MapGenCaves::generateCaveNode(std::int64_t l, int i, int j, std::uint8_t* abyte0, double d, double d1, double d2, float f, float f1, float f2, int k, int i1, double d3)
{
    double d4 = i * 16 + 8;
    double d5 = j * 16 + 8;
    float f3 = 0.0f;
    float f4 = 0.0f;
    RevisionEngine::util::Random random(l);
    if (i1 <= 0)
    {
        int j1 = range * 16 - 16;
        i1 = j1 - random.nextInt(j1 / 4);
    }
    bool flag = false;
    if (k == -1)
    {
        k = i1 / 2;
        flag = true;
    }
    int k1 = random.nextInt(i1 / 2) + i1 / 4;
    bool flag1 = random.nextInt(6) == 0;
    for (; k < i1; k++)
    {
        double d6 = 1.5 + (double)(RevisionEngine::util::MathHelper::sin(((float)k * 3.141593f) / (float)i1) * f * 1.0f);
        double d7 = d6 * d3;
        float f5 = RevisionEngine::util::MathHelper::cos(f2);
        float f6 = RevisionEngine::util::MathHelper::sin(f2);
        d += RevisionEngine::util::MathHelper::cos(f1) * f5;
        d1 += f6;
        d2 += RevisionEngine::util::MathHelper::sin(f1) * f5;
        if (flag1)
        {
            f2 *= 0.92f;
        }
        else
        {
            f2 *= 0.7f;
        }
        f2 += f4 * 0.1f;
        f1 += f3 * 0.1f;
        f4 *= 0.9f;
        f3 *= 0.75f;
        float nf1a = random.nextFloat();
        float nf1b = random.nextFloat();
        float nf1c = random.nextFloat();
        f4 += (nf1a - nf1b) * nf1c * 2.0f;
        float nf2a = random.nextFloat();
        float nf2b = random.nextFloat();
        float nf2c = random.nextFloat();
        f3 += (nf2a - nf2b) * nf2c * 4.0f;
        if (!flag && k == k1 && f > 1.0f && i1 > 0)
        {
            std::int64_t seed1 = random.nextLong();
            float size1 = random.nextFloat() * 0.5f + 0.5f;
            generateCaveNode(seed1, i, j, abyte0, d, d1, d2, size1, f1 - 1.570796f, f2 / 3.0f, k, i1, 1.0);
            std::int64_t seed2 = random.nextLong();
            float size2 = random.nextFloat() * 0.5f + 0.5f;
            generateCaveNode(seed2, i, j, abyte0, d, d1, d2, size2, f1 + 1.570796f, f2 / 3.0f, k, i1, 1.0);
            return;
        }
        if (!flag && random.nextInt(4) == 0)
        {
            continue;
        }
        double d8a = d - d4;
        double d9a = d2 - d5;
        double d10a = i1 - k;
        double d11 = f + 2.0f + 16.0f;
        if ((d8a * d8a + d9a * d9a) - d10a * d10a > d11 * d11)
        {
            return;
        }
        if (d < d4 - 16.0 - d6 * 2.0 || d2 < d5 - 16.0 - d6 * 2.0 || d > d4 + 16.0 + d6 * 2.0 || d2 > d5 + 16.0 + d6 * 2.0)
        {
            continue;
        }
        int d8 = RevisionEngine::util::MathHelper::floor_double(d - d6) - i * 16 - 1;
        int l1 = (RevisionEngine::util::MathHelper::floor_double(d + d6) - i * 16) + 1;
        int d9 = RevisionEngine::util::MathHelper::floor_double(d1 - d7) - 1;
        int i2 = RevisionEngine::util::MathHelper::floor_double(d1 + d7) + 1;
        int d10 = RevisionEngine::util::MathHelper::floor_double(d2 - d6) - j * 16 - 1;
        int j2 = (RevisionEngine::util::MathHelper::floor_double(d2 + d6) - j * 16) + 1;
        if (d8 < 0)
        {
            d8 = 0;
        }
        if (l1 > 16)
        {
            l1 = 16;
        }
        if (d9 < 1)
        {
            d9 = 1;
        }
        if (i2 > worldObj->worldHeight - 8)
        {
            i2 = worldObj->worldHeight - 8;
        }
        if (d10 < 0)
        {
            d10 = 0;
        }
        if (j2 > 16)
        {
            j2 = 16;
        }
        bool flag2 = false;
        for (int k2 = d8; !flag2 && k2 < l1; k2++)
        {
            for (int i3 = d10; !flag2 && i3 < j2; i3++)
            {
                for (int j3 = i2 + 1; !flag2 && j3 >= d9 - 1; j3--)
                {
                    int k3 = (k2 * 16 + i3) * worldObj->worldHeight + j3;
                    if (j3 < 0 || j3 >= worldObj->worldHeight)
                    {
                        continue;
                    }
                    if (abyte0[k3] == Block::waterMoving->blockID || abyte0[k3] == Block::waterStill->blockID)
                    {
                        flag2 = true;
                    }
                    if (j3 != d9 - 1 && k2 != d8 && k2 != l1 - 1 && i3 != d10 && i3 != j2 - 1)
                    {
                        j3 = d9;
                    }
                }
            }
        }

        if (flag2)
        {
            continue;
        }
        for (int l2 = d8; l2 < l1; l2++)
        {
            double d12 = (((double)(l2 + i * 16) + 0.5) - d) / d6;
            for (int l3 = d10; l3 < j2; l3++)
            {
                double d13 = (((double)(l3 + j * 16) + 0.5) - d2) / d6;
                int i4 = (l2 * 16 + l3) * worldObj->worldHeight + i2;
                bool flag3 = false;
                if (d12 * d12 + d13 * d13 >= 1.0)
                {
                    continue;
                }
                int j4 = i2 - 1;
                while (j4 >= d9)
                {
                    double d14 = (((double)j4 + 0.5) - d1) / d7;
                    if (d14 > -0.69999999999999996 && d12 * d12 + d14 * d14 + d13 * d13 < 1.0)
                    {
                        std::uint8_t byte0 = abyte0[i4];
                        if (byte0 == ((Block*)Block::grass)->blockID)
                        {
                            flag3 = true;
                        }
                        if (byte0 == Block::stone->blockID || byte0 == Block::dirt->blockID || byte0 == ((Block*)Block::grass)->blockID)
                        {
                            if (j4 < 10)
                            {
                                abyte0[i4] = static_cast<std::uint8_t>(Block::lavaMoving->blockID);
                            }
                            else
                            {
                                abyte0[i4] = 0;
                                if (flag3 && abyte0[i4 - 1] == Block::dirt->blockID)
                                {
                                    abyte0[i4 - 1] = static_cast<std::uint8_t>(worldObj->getWorldChunkManager()->getBiomeGenAt(l2 + i * 16, l3 + j * 16)->topBlock);
                                }
                            }
                        }
                    }
                    i4--;
                    j4--;
                }
            }
        }

        if (flag)
        {
            break;
        }
    }
}

void MapGenCaves::recursiveGenerate(World* world, int i, int j, int k, int l, std::uint8_t* abyte0)
{
    int i1 = rand.nextInt(rand.nextInt(rand.nextInt(40) + 1) + 1);
    if (rand.nextInt(15) != 0)
    {
        i1 = 0;
    }
    for (int j1 = 0; j1 < i1; j1++)
    {
        double d = i * 16 + rand.nextInt(16);
        double d1 = rand.nextInt(rand.nextInt(world->worldHeight - 8) + 8);
        double d2 = j * 16 + rand.nextInt(16);
        int k1 = 1;
        if (rand.nextInt(4) == 0)
        {
            generateLargeCaveNode(rand.nextLong(), k, l, abyte0, d, d1, d2);
            k1 += rand.nextInt(4);
        }
        for (int l1 = 0; l1 < k1; l1++)
        {
            float f = rand.nextFloat() * 3.141593f * 2.0f;
            float f1 = ((rand.nextFloat() - 0.5f) * 2.0f) / 8.0f;
            // Java: f2 = nextFloat() * 2.0F + nextFloat(); drawn left to right.
            float f2a = rand.nextFloat();
            float f2b = rand.nextFloat();
            float f2 = f2a * 2.0f + f2b;
            if (rand.nextInt(10) == 0)
            {
                // Java: f2 *= nextFloat() * nextFloat() * 3F + 1.0F.
                float f2c = rand.nextFloat();
                float f2d = rand.nextFloat();
                f2 *= f2c * f2d * 3.0f + 1.0f;
            }
            generateCaveNode(rand.nextLong(), k, l, abyte0, d, d1, d2, f2, f, f1, 0, 0, 1.0);
        }
    }
}

} // namespace RevisionEngine
