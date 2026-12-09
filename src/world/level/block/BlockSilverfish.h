#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Stone block that hides a silverfish.
class BlockSilverfish : public Block
{
    friend class Block;
public:
    BlockSilverfish(int i);

    static bool getPosingIdByMetadata(int i);
    static int func_35304_f(int i);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    void onBlockDestroyedByPlayer(World* world, int i, int j, int k, int l) override;

protected:
    ItemStack* createStackedBlock(int i) override;
};

} // namespace RevisionEngine
