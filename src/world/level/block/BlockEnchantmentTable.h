#pragma once

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine
{

class TileEntity;

// Enchantment table that opens enchanting.
class BlockEnchantmentTable : public BlockContainer
{
    friend class Block;
public:
    bool renderAsNormalBlock() override;
    bool isOpaqueCube() override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getBlockTextureFromSide(int i) override;
    TileEntity* getBlockEntity() override;

protected:
    BlockEnchantmentTable(int i);
};

} // namespace RevisionEngine
