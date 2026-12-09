#pragma once

#include "world/level/block/BlockRail.h"

namespace RevisionEngine
{

// Rail that powers redstone when a cart passes.
class BlockDetectorRail : public BlockRail
{
    friend class Block;
public:
    BlockDetectorRail(int i, int j);

    int tickRate() override;
    bool canProvidePower() override;
    virtual void onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity) override;
    virtual void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    virtual bool isPoweringTo(World* world, int i, int j, int k, int l) override;
    virtual bool isIndirectlyPoweringTo(World* world, int i, int j, int k, int l) override;

private:
    void setStateIfMinecartInteractsWithRail(World* world, int i, int j, int k, int l);
};

} // namespace RevisionEngine
