#pragma once

#include "world/level/block/BlockFluid.h"

#include <array>

namespace RevisionEngine
{

// Flowing fluid that spreads to neighbors.
class BlockFlowing : public BlockFluid
{
    friend class Block;
public:
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    void onBlockAdded(World* world, int i, int j, int k) override;

protected:
    BlockFlowing(int i, Material* material);
    int getSmallestFlowDecay(World* world, int i, int j, int k, int l);

private:
    void updateFlow(World* world, int i, int j, int k);
    void flowIntoBlock(World* world, int i, int j, int k, int l);
    int calculateFlowCost(World* world, int i, int j, int k, int l, int i1);
    bool* getOptimalFlowDirections(World* world, int i, int j, int k);
    bool blockBlocksFlow(World* world, int i, int j, int k);
    bool liquidCanDisplaceBlock(World* world, int i, int j, int k);

    int numAdjacentSources;
    std::array<bool, 4> isOptimalFlowDirection;
    std::array<int, 4> flowCost;
};

} // namespace RevisionEngine