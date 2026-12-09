#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Redstone ore that lights when stepped on.
class BlockRedstoneOre : public Block
{
    friend class Block;
public:
    int tickRate() override;
    void onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    void onEntityWalking(World* world, int i, int j, int k, Entity* entity) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    void updateTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDroppedWithBonus(int i, RevisionEngine::util::Random& random) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    ItemStack* createStackedBlock(int i) override;
    void dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1) override;

protected:
    BlockRedstoneOre(int i, int j, bool flag);

private:
    void glow(World* world, int i, int j, int k);
    void sparkle(World* world, int i, int j, int k);

    bool glowing;
};

} // namespace RevisionEngine
