#include "world/level/levelgen/feature/WorldGenBigTree.h"

#include <cmath>
#include <cstdint>
#include <cstdlib>

#include "world/level/block/Block.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

const std::int8_t WorldGenBigTree::otherCoordPairs[6] = {2, 0, 0, 1, 2, 1};

WorldGenBigTree::WorldGenBigTree(bool flag) : WorldGenerator(flag), rand(), worldObj(nullptr)
{
    basePos[0] = 0;
    basePos[1] = 0;
    basePos[2] = 0;
    heightLimit = 0;
    heightAttenuation = 0.61799999999999999;
    field_875_h = 1.0;
    field_874_i = 0.38100000000000001;
    field_873_j = 1.0;
    field_872_k = 1.0;
    trunkSize = 1;
    heightLimitLimit = 12;
    leafDistanceLimit = 4;
}

void WorldGenBigTree::func_517_a(double d, double d1, double d2)
{
    heightLimitLimit = static_cast<int>(d * 12.0);
    if (d > 0.5)
    {
        leafDistanceLimit = 5;
    }
    field_873_j = d1;
    field_872_k = d2;
}

void WorldGenBigTree::generateLeafNodeList()
{
    height = static_cast<int>((double)heightLimit * heightAttenuation);
    if (height >= heightLimit)
    {
        height = heightLimit - 1;
    }
    int i = static_cast<int>(1.3819999999999999 + std::pow((field_872_k * (double)heightLimit) / 13.0, 2.0));
    if (i < 1)
    {
        i = 1;
    }
    std::vector<std::array<int, 4>> ai(static_cast<std::size_t>(i * heightLimit));
    int j = (basePos[1] + heightLimit) - leafDistanceLimit;
    int k = 1;
    int l = basePos[1] + height;
    int i1 = j - basePos[1];
    ai[0][0] = basePos[0];
    ai[0][1] = j;
    ai[0][2] = basePos[2];
    ai[0][3] = l;
    j--;
    while (i1 >= 0)
    {
        int j1 = 0;
        float f = func_528_a(i1);
        if (f < 0.0f)
        {
            j--;
            i1--;
        }
        else
        {
            double d = 0.5;
            for (; j1 < i; j1++)
            {
                double d1 = field_873_j * ((double)f * ((double)rand.nextFloat() + 0.32800000000000001));
                double d2 = (double)rand.nextFloat() * 2.0 * 3.1415899999999999;
                int k1 = RevisionEngine::util::MathHelper::floor_double(d1 * std::sin(d2) + (double)basePos[0] + d);
                int l1 = RevisionEngine::util::MathHelper::floor_double(d1 * std::cos(d2) + (double)basePos[2] + d);
                int ai1[3] = {k1, j, l1};
                int ai2[3] = {k1, j + leafDistanceLimit, l1};
                if (checkBlockLine(ai1, ai2) != -1)
                {
                    continue;
                }
                int ai3[3] = {basePos[0], basePos[1], basePos[2]};
                double d3 = std::sqrt(std::pow(std::abs(basePos[0] - ai1[0]), 2.0) + std::pow(std::abs(basePos[2] - ai1[2]), 2.0));
                double d4 = d3 * field_874_i;
                if ((double)ai1[1] - d4 > (double)l)
                {
                    ai3[1] = l;
                }
                else
                {
                    ai3[1] = static_cast<int>((double)ai1[1] - d4);
                }
                if (checkBlockLine(ai3, ai1) == -1)
                {
                    ai[k][0] = k1;
                    ai[k][1] = j;
                    ai[k][2] = l1;
                    ai[k][3] = ai3[1];
                    k++;
                }
            }
            j--;
            i1--;
        }
    }
    leafNodes.assign(ai.begin(), ai.begin() + k);
}

void WorldGenBigTree::func_523_a(int i, int j, int k, float f, std::int8_t byte0, int l)
{
    int i1 = static_cast<int>((double)f + 0.61799999999999999);
    std::int8_t byte1 = otherCoordPairs[byte0];
    std::int8_t byte2 = otherCoordPairs[byte0 + 3];
    int ai[3] = {i, j, k};
    int ai1[3] = {0, 0, 0};
    int j1 = -i1;
    int k1 = -i1;
    (void)k1;
    ai1[byte0] = ai[byte0];
    for (; j1 <= i1; j1++)
    {
        ai1[byte1] = ai[byte1] + j1;
        for (int l1 = -i1; l1 <= i1;)
        {
            double d = std::sqrt(std::pow((double)std::abs(j1) + 0.5, 2.0) + std::pow((double)std::abs(l1) + 0.5, 2.0));
            if (d > (double)f)
            {
                l1++;
            }
            else
            {
                ai1[byte2] = ai[byte2] + l1;
                int i2 = worldObj->getBlockId(ai1[0], ai1[1], ai1[2]);
                if (i2 != 0 && i2 != ((Block*)Block::leaves)->blockID)
                {
                    l1++;
                }
                else
                {
                    func_41060_a(worldObj, ai1[0], ai1[1], ai1[2], l, 0);
                    l1++;
                }
            }
        }
    }
}

float WorldGenBigTree::func_528_a(int i)
{
    if ((double)i < (double)(float)heightLimit * 0.29999999999999999)
    {
        return -1.618f;
    }
    float f = (float)heightLimit / 2.0f;
    float f1 = (float)heightLimit / 2.0f - (float)i;
    float f2;
    if (f1 == 0.0f)
    {
        f2 = f;
    }
    else if (std::abs(f1) >= f)
    {
        f2 = 0.0f;
    }
    else
    {
        f2 = (float)std::sqrt(std::pow(std::abs(f), 2.0) - std::pow(std::abs(f1), 2.0));
    }
    f2 *= 0.5f;
    return f2;
}

float WorldGenBigTree::func_526_b(int i)
{
    if (i < 0 || i >= leafDistanceLimit)
    {
        return -1.0f;
    }
    return i != 0 && i != leafDistanceLimit - 1 ? 3.0f : 2.0f;
}

void WorldGenBigTree::generateLeafNode(int i, int j, int k)
{
    int l = j;
    for (int i1 = j + leafDistanceLimit; l < i1; l++)
    {
        float f = func_526_b(l - j);
        func_523_a(i, l, k, f, (std::int8_t)1, ((Block*)Block::leaves)->blockID);
    }
}

void WorldGenBigTree::placeBlockLine(int ai[3], int ai1[3], int i)
{
    int ai2[3] = {0, 0, 0};
    std::int8_t byte0 = 0;
    int j = 0;
    for (; byte0 < 3; byte0++)
    {
        ai2[byte0] = ai1[byte0] - ai[byte0];
        if (std::abs(ai2[byte0]) > std::abs(ai2[j]))
        {
            j = byte0;
        }
    }

    if (ai2[j] == 0)
    {
        return;
    }
    std::int8_t byte1 = otherCoordPairs[j];
    std::int8_t byte2 = otherCoordPairs[j + 3];
    std::int8_t byte3;
    if (ai2[j] > 0)
    {
        byte3 = 1;
    }
    else
    {
        byte3 = -1;
    }
    double d = (double)ai2[byte1] / (double)ai2[j];
    double d1 = (double)ai2[byte2] / (double)ai2[j];
    int ai3[3] = {0, 0, 0};
    int k = 0;
    for (int l = ai2[j] + byte3; k != l; k += byte3)
    {
        ai3[j] = RevisionEngine::util::MathHelper::floor_double((double)(ai[j] + k) + 0.5);
        ai3[byte1] = RevisionEngine::util::MathHelper::floor_double((double)ai[byte1] + (double)k * d + 0.5);
        ai3[byte2] = RevisionEngine::util::MathHelper::floor_double((double)ai[byte2] + (double)k * d1 + 0.5);
        func_41060_a(worldObj, ai3[0], ai3[1], ai3[2], i, 0);
    }
}

void WorldGenBigTree::generateLeaves()
{
    int i = 0;
    for (int j = static_cast<int>(leafNodes.size()); i < j; i++)
    {
        int k = leafNodes[i][0];
        int l = leafNodes[i][1];
        int i1 = leafNodes[i][2];
        generateLeafNode(k, l, i1);
    }
}

bool WorldGenBigTree::leafNodeNeedsBase(int i)
{
    return (double)i >= (double)heightLimit * 0.20000000000000001;
}

void WorldGenBigTree::generateTrunk()
{
    int i = basePos[0];
    int j = basePos[1];
    int k = basePos[1] + height;
    int l = basePos[2];
    int ai[3] = {i, j, l};
    int ai1[3] = {i, k, l};
    placeBlockLine(ai, ai1, Block::wood->blockID);
    if (trunkSize == 2)
    {
        ai[0]++;
        ai1[0]++;
        placeBlockLine(ai, ai1, Block::wood->blockID);
        ai[2]++;
        ai1[2]++;
        placeBlockLine(ai, ai1, Block::wood->blockID);
        ai[0]--;
        ai1[0]--;
        placeBlockLine(ai, ai1, Block::wood->blockID);
    }
}

void WorldGenBigTree::generateLeafNodeBases()
{
    int i = 0;
    int j = static_cast<int>(leafNodes.size());
    int ai[3] = {basePos[0], basePos[1], basePos[2]};
    for (; i < j; i++)
    {
        int ai1[3] = {leafNodes[i][0], leafNodes[i][1], leafNodes[i][2]};
        ai[1] = leafNodes[i][3];
        int k = ai[1] - basePos[1];
        if (leafNodeNeedsBase(k))
        {
            placeBlockLine(ai, ai1, Block::wood->blockID);
        }
    }
}

int WorldGenBigTree::checkBlockLine(int ai[3], int ai1[3])
{
    int ai2[3] = {0, 0, 0};
    std::int8_t byte0 = 0;
    int i = 0;
    for (; byte0 < 3; byte0++)
    {
        ai2[byte0] = ai1[byte0] - ai[byte0];
        if (std::abs(ai2[byte0]) > std::abs(ai2[i]))
        {
            i = byte0;
        }
    }

    if (ai2[i] == 0)
    {
        return -1;
    }
    std::int8_t byte1 = otherCoordPairs[i];
    std::int8_t byte2 = otherCoordPairs[i + 3];
    std::int8_t byte3;
    if (ai2[i] > 0)
    {
        byte3 = 1;
    }
    else
    {
        byte3 = -1;
    }
    double d = (double)ai2[byte1] / (double)ai2[i];
    double d1 = (double)ai2[byte2] / (double)ai2[i];
    int ai3[3] = {0, 0, 0};
    int j = 0;
    int k = ai2[i] + byte3;
    do
    {
        if (j == k)
        {
            break;
        }
        ai3[i] = ai[i] + j;
        ai3[byte1] = RevisionEngine::util::MathHelper::floor_double((double)ai[byte1] + (double)j * d);
        ai3[byte2] = RevisionEngine::util::MathHelper::floor_double((double)ai[byte2] + (double)j * d1);
        int l = worldObj->getBlockId(ai3[0], ai3[1], ai3[2]);
        if (l != 0 && l != ((Block*)Block::leaves)->blockID)
        {
            break;
        }
        j += byte3;
    }
    while (true);
    if (j == k)
    {
        return -1;
    }
    else
    {
        return std::abs(j);
    }
}

bool WorldGenBigTree::validTreeLocation()
{
    int ai[3] = {basePos[0], basePos[1], basePos[2]};
    int ai1[3] = {basePos[0], (basePos[1] + heightLimit) - 1, basePos[2]};
    int i = worldObj->getBlockId(basePos[0], basePos[1] - 1, basePos[2]);
    if (i != ((Block*)Block::grass)->blockID && i != Block::dirt->blockID)
    {
        return false;
    }
    int j = checkBlockLine(ai, ai1);
    if (j == -1)
    {
        return true;
    }
    if (j < 6)
    {
        return false;
    }
    else
    {
        heightLimit = j;
        return true;
    }
}

bool WorldGenBigTree::generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k)
{
    worldObj = world;
    std::int64_t l = random.nextLong();
    rand.setSeed(l);
    basePos[0] = i;
    basePos[1] = j;
    basePos[2] = k;
    if (heightLimit == 0)
    {
        heightLimit = 5 + rand.nextInt(heightLimitLimit);
    }
    if (!validTreeLocation())
    {
        return false;
    }
    else
    {
        generateLeafNodeList();
        generateLeaves();
        generateTrunk();
        generateLeafNodeBases();
        return true;
    }
}

} // namespace RevisionEngine
