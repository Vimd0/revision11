#pragma once

#include "world/level/levelgen/WorldGenerator.h"

namespace RevisionEngine
{

// mushroomType selects brown (0) or red (1) mushroom caps; -1 picks at random.
class WorldGenBigMushroom : public WorldGenerator
{
public:
    explicit WorldGenBigMushroom(int i);
    WorldGenBigMushroom();

    bool generate(World* world, RevisionEngine::util::Random& random, int i, int j, int k) override;

private:
    int mushroomType;
};

} // namespace RevisionEngine

