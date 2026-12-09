#include "world/level/levelgen/MapGenCavesHell.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/World.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

MapGenCavesHell::MapGenCavesHell()
{
}

void MapGenCavesHell::generateLargeCaveNode(int i, int j, std::uint8_t* abyte0, double d, double d1, double d2)
{
    generateCaveNode(i, j, abyte0, d, d1, d2, 1.0f + rand.nextFloat() * 6.0f, 0.0f, 0.0f, -1, -1, 0.5);
}

void MapGenCavesHell::generateCaveNode(int i, int j, std::uint8_t* abyte0, double d, double d1, double d2, float f, float f1, float f2, int k, int l, double d3)
{
    double d4 = i * 16 + 8;
    double d5 = j * 16 + 8;
    float f3 = 0.0f;
    float f4 = 0.0f;
    RevisionEngine::util::Random random(rand.nextLong());
    if (l <= 0)
    {
        int i1 = range * 16 - 16;
        l = i1 - random.nextInt(i1 / 4);
    }
    bool flag = false;
    if (k == -1)
    {
        k = l / 2;
        flag = true;
    }
    int j1 = random.nextInt(l / 2) + l / 4;
    bool flag1 = random.nextInt(6) == 0;
    for (; k < l; k++)
    {
        double d6 = 1.5 + (double)(RevisionEngine::util::MathHelper::sin(((float)k * 3.141593f) / (float)l) * f * 1.0f);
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
        // Java evaluates each (nextFloat() - nextFloat()) * nextFloat() left to
        // right; MSVC evaluates right to left, so decompose into ordered draws.
        float nf1a = random.nextFloat();
        float nf1b = random.nextFloat();
        float nf1c = random.nextFloat();
        f4 += (nf1a - nf1b) * nf1c * 2.0f;
        float nf2a = random.nextFloat();
        float nf2b = random.nextFloat();
        float nf2c = random.nextFloat();
        f3 += (nf2a - nf2b) * nf2c * 4.0f;
        if (!flag && k == j1 && f > 1.0f)
        {
            generateCaveNode(i, j, abyte0, d, d1, d2, random.nextFloat() * 0.5f + 0.5f, f1 - 1.570796f, f2 / 3.0f, k, l, 1.0);
            generateCaveNode(i, j, abyte0, d, d1, d2, random.nextFloat() * 0.5f + 0.5f, f1 + 1.570796f, f2 / 3.0f, k, l, 1.0);
            return;
        }
        if (!flag && random.nextInt(4) == 0)
        {
            continue;
        }
        double d8a = d - d4;
        double d9a = d2 - d5;
        double d10a = l - k;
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
        int k1 = (RevisionEngine::util::MathHelper::floor_double(d + d6) - i * 16) + 1;
        int d9 = RevisionEngine::util::MathHelper::floor_double(d1 - d7) - 1;
        int l1 = RevisionEngine::util::MathHelper::floor_double(d1 + d7) + 1;
        int d10 = RevisionEngine::util::MathHelper::floor_double(d2 - d6) - j * 16 - 1;
        int i2 = (RevisionEngine::util::MathHelper::floor_double(d2 + d6) - j * 16) + 1;
        if (d8 < 0)
        {
            d8 = 0;
        }
        if (k1 > 16)
        {
            k1 = 16;
        }
        if (d9 < 1)
        {
            d9 = 1;
        }
        if (l1 > worldObj->worldHeight - 8)
        {
            l1 = worldObj->worldHeight - 8;
        }
        if (d10 < 0)
        {
            d10 = 0;
        }
        if (i2 > 16)
        {
            i2 = 16;
        }
        bool flag2 = false;
        for (int j2 = d8; !flag2 && j2 < k1; j2++)
        {
            for (int l2 = d10; !flag2 && l2 < i2; l2++)
            {
                for (int i3 = l1 + 1; !flag2 && i3 >= d9 - 1; i3--)
                {
                    int j3 = (j2 * 16 + l2) * worldObj->worldHeight + i3;
                    if (i3 < 0 || i3 >= worldObj->worldHeight)
                    {
                        continue;
                    }
                    if (abyte0[j3] == Block::lavaMoving->blockID || abyte0[j3] == Block::lavaStill->blockID)
                    {
                        flag2 = true;
                    }
                    if (i3 != d9 - 1 && j2 != d8 && j2 != k1 - 1 && l2 != d10 && l2 != i2 - 1)
                    {
                        i3 = d9;
                    }
                }
            }
        }
        if (flag2)
        {
            continue;
        }
        for (int k2 = d8; k2 < k1; k2++)
        {
            double d12 = (((double)(k2 + i * 16) + 0.5) - d) / d6;
            for (int k3 = d10; k3 < i2; k3++)
            {
                double d13 = (((double)(k3 + j * 16) + 0.5) - d2) / d6;
                int l3 = (k2 * 16 + k3) * worldObj->worldHeight + l1;
                for (int i4 = l1 - 1; i4 >= d9; i4--)
                {
                    double d14 = (((double)i4 + 0.5) - d1) / d7;
                    if (d14 > -0.69999999999999996 && d12 * d12 + d14 * d14 + d13 * d13 < 1.0)
                    {
                        std::uint8_t byte0 = abyte0[l3];
                        if (byte0 == Block::netherrack->blockID || byte0 == Block::dirt->blockID || byte0 == Block::grass->blockID)
                        {
                            abyte0[l3] = 0;
                        }
                    }
                    l3--;
                }
            }
        }
        if (flag)
        {
            break;
        }
    }
}

void MapGenCavesHell::recursiveGenerate(World* world, int i, int j, int k, int l, std::uint8_t* abyte0)
{
    int i1 = rand.nextInt(rand.nextInt(rand.nextInt(10) + 1) + 1);
    if (rand.nextInt(5) != 0)
    {
        i1 = 0;
    }
    for (int j1 = 0; j1 < i1; j1++)
    {
        double d = i * 16 + rand.nextInt(16);
        double d1 = rand.nextInt(world->worldHeight);
        double d2 = j * 16 + rand.nextInt(16);
        int k1 = 1;
        if (rand.nextInt(4) == 0)
        {
            generateLargeCaveNode(k, l, abyte0, d, d1, d2);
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
            generateCaveNode(k, l, abyte0, d, d1, d2, f2 * 2.0f, f, f1, 0, 0, 0.5);
        }
    }
}

} // namespace RevisionEngine
