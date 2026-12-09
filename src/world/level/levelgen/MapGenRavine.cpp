#include "world/level/levelgen/MapGenRavine.h"

#include <cstdint>

#include "world/level/biome/BiomeGenBase.h"
#include "world/level/block/Block.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

MapGenRavine::MapGenRavine() : MapGenBase(), field_35627_a()
{
}

void MapGenRavine::func_35626_a(std::int64_t l, int i, int j, std::uint8_t* abyte0, double d, double d1, double d2, float f, float f1, float f2, int k, int i1, double d3)
{
    RevisionEngine::util::Random random(l);
    double d4 = i * 16 + 8;
    double d5 = j * 16 + 8;
    float f3 = 0.0f;
    float f4 = 0.0f;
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
    float f5 = 1.0f;
    for (int k1 = 0; k1 < worldObj->worldHeight; k1++)
    {
        if (k1 == 0 || random.nextInt(3) == 0)
        {
            // Java: 1.0F + nextFloat() * nextFloat() * 1.0F, drawn left to right.
            float f5a = random.nextFloat();
            float f5b = random.nextFloat();
            f5 = 1.0f + f5a * f5b * 1.0f;
        }
        field_35627_a[static_cast<std::size_t>(k1)] = f5 * f5;
    }

    for (; k < i1; k++)
    {
        double d6 = 1.5 + (double)(RevisionEngine::util::MathHelper::sin(((float)k * 3.141593f) / (float)i1) * f * 1.0f);
        double d7 = d6 * d3;
        d6 *= (double)random.nextFloat() * 0.25 + 0.75;
        d7 *= (double)random.nextFloat() * 0.25 + 0.75;
        float f6 = RevisionEngine::util::MathHelper::cos(f2);
        float f7 = RevisionEngine::util::MathHelper::sin(f2);
        d += RevisionEngine::util::MathHelper::cos(f1) * f6;
        d1 += f7;
        d2 += RevisionEngine::util::MathHelper::sin(f1) * f6;
        f2 *= 0.7f;
        f2 += f4 * 0.05f;
        f1 += f3 * 0.05f;
        f4 *= 0.8f;
        f3 *= 0.5f;
        float nf1a = random.nextFloat();
        float nf1b = random.nextFloat();
        float nf1c = random.nextFloat();
        f4 += (nf1a - nf1b) * nf1c * 2.0f;
        float nf2a = random.nextFloat();
        float nf2b = random.nextFloat();
        float nf2c = random.nextFloat();
        f3 += (nf2a - nf2b) * nf2c * 4.0f;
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
        bool flag1 = false;
        for (int k2 = d8; !flag1 && k2 < l1; k2++)
        {
            for (int i3 = d10; !flag1 && i3 < j2; i3++)
            {
                for (int j3 = i2 + 1; !flag1 && j3 >= d9 - 1; j3--)
                {
                    int k3 = (k2 * 16 + i3) * worldObj->worldHeight + j3;
                    if (j3 < 0 || j3 >= worldObj->worldHeight)
                    {
                        continue;
                    }
                    if (abyte0[k3] == Block::waterMoving->blockID || abyte0[k3] == Block::waterStill->blockID)
                    {
                        flag1 = true;
                    }
                    if (j3 != d9 - 1 && k2 != d8 && k2 != l1 - 1 && i3 != d10 && i3 != j2 - 1)
                    {
                        j3 = d9;
                    }
                }
            }
        }

        if (flag1)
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
                bool flag2 = false;
                if (d12 * d12 + d13 * d13 >= 1.0)
                {
                    continue;
                }
                int j4 = i2 - 1;
                while (j4 >= d9)
                {
                    double d14 = (((double)j4 + 0.5) - d1) / d7;
                    if ((d12 * d12 + d13 * d13) * (double)field_35627_a[static_cast<std::size_t>(j4)] + (d14 * d14) / 6.0 < 1.0)
                    {
                        std::uint8_t byte0 = abyte0[i4];
                        if (byte0 == ((Block*)Block::grass)->blockID)
                        {
                            flag2 = true;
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
                                if (flag2 && abyte0[i4 - 1] == Block::dirt->blockID)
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

void MapGenRavine::recursiveGenerate(World* world, int i, int j, int k, int l, std::uint8_t* abyte0)
{
    (void)world;
    if (rand.nextInt(50) != 0)
    {
        return;
    }
    double d = i * 16 + rand.nextInt(16);
    double d1 = rand.nextInt(rand.nextInt(40) + 8) + 20;
    double d2 = j * 16 + rand.nextInt(16);
    int i1 = 1;
    for (int j1 = 0; j1 < i1; j1++)
    {
        float f = rand.nextFloat() * 3.141593f * 2.0f;
        float f1 = ((rand.nextFloat() - 0.5f) * 2.0f) / 8.0f;
        // Java: (nextFloat() * 2.0F + nextFloat()) * 2.0F, drawn left to right.
        float ra = rand.nextFloat();
        float rb = rand.nextFloat();
        float f2 = (ra * 2.0f + rb) * 2.0f;
        func_35626_a(rand.nextLong(), k, l, abyte0, d, d1, d2, f2, f, f1, 0, 0, 3.0);
    }
}

} // namespace RevisionEngine
