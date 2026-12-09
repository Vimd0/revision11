#pragma once

#include "world/level/levelgen/WorldGenerator.h"

#include <vector>

namespace RevisionEngine
{

class WeightedRandomChestContent;

// Places a loot chest with torches near the spawn.
class WorldGeneratorBonusChest : public WorldGenerator
{
public:
    WorldGeneratorBonusChest(const std::vector<WeightedRandomChestContent*>& content, int itemsToGenerate);

    bool generate(World* world, util::Random& random, int x, int y, int z) override;

private:
    std::vector<WeightedRandomChestContent*> theBonusChestGenerator;
    int itemsToGenerateInBonusChest;
};

} // namespace RevisionEngine
