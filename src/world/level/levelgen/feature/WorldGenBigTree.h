#pragma once

#include <array>
#include <vector>

#include "world/level/levelgen/WorldGenerator.h"
#include "util/Random.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;

// Grows a large tree with a branching trunk.
class WorldGenBigTree : public WorldGenerator
{
public:
    explicit WorldGenBigTree(bool flag);

    void func_517_a(double d, double d1, double d2) override;
    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    static const std::int8_t otherCoordPairs[6];

    RevisionEngine::util::Random rand;
    World* worldObj;
    int basePos[3];
    int heightLimit;
    int height;
    double heightAttenuation;
    double field_875_h;
    double field_874_i;
    double field_873_j;
    double field_872_k;
    int trunkSize;
    int heightLimitLimit;
    int leafDistanceLimit;
    std::vector<std::array<int, 4>> leafNodes;

    void generateLeafNodeList();
    void func_523_a(int i, int j, int k, float f, std::int8_t byte0, int l);
    float func_528_a(int i);
    float func_526_b(int i);
    void generateLeafNode(int i, int j, int k);
    void placeBlockLine(int ai[3], int ai1[3], int i);
    void generateLeaves();
    bool leafNodeNeedsBase(int i);
    void generateTrunk();
    void generateLeafNodeBases();
    int checkBlockLine(int ai[3], int ai1[3]);
    bool validTreeLocation();
};

} // namespace RevisionEngine

