#pragma once

#include "world/level/block/BlockFlower.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

// Dead bush that drops sticks.
class BlockDeadBush : public BlockFlower
{
    friend class Block;
public:
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;

protected:
    BlockDeadBush(int i, int j);

    bool canThisPlantGrowOnThisBlockID(int i) override;
};

} // namespace RevisionEngine
