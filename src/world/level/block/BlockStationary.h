#pragma once

#include "world/level/block/BlockFluid.h"

namespace RevisionEngine
{

// Still fluid block in the world.
class BlockStationary : public BlockFluid
{
    friend class Block;
public:
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;

protected:
    BlockStationary(int i, Material* material);

private:
    void setNotStationary(World* world, int i, int j, int k);
    bool isFlammable(World* world, int i, int j, int k);
};

} // namespace RevisionEngine