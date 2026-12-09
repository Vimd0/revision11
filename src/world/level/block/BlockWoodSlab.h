#pragma once

#include "world/level/block/BlockStep.h"

namespace RevisionEngine
{

// Wooden slab with species metadata.
class BlockWoodSlab : public BlockStep
{
public:
    BlockWoodSlab(int i, bool flag);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;

protected:
    int damageDropped(int i) override;
    ItemStack* createStackedBlock(int i) override;
};

} // namespace RevisionEngine
