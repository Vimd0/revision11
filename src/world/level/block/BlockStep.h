#pragma once

#include "world/level/block/Block.h"

#include <string>

namespace RevisionEngine
{

// Slab with half and double states.
class BlockStep : public Block
{
    friend class Block;
public:
    static const std::string blockStepTypes[6];

    BlockStep(int i, bool flag);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getBlockTextureFromSide(int i) override;
    bool isOpaqueCube() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    bool renderAsNormalBlock() override;

    // True when this block is the double-slab variant.
    bool isDoubleSlab() const
    {
        return blockType;
    }

protected:
    int damageDropped(int i) override;
    ItemStack* createStackedBlock(int i) override;

private:
    bool blockType;
};

} // namespace RevisionEngine
