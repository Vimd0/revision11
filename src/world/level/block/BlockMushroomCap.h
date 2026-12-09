#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Mushroom cap with pore and stem textures.
class BlockMushroomCap : public Block
{
    friend class Block;
public:
    BlockMushroomCap(int i, Material* material, int j, int k);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;

private:
    int mushroomType;
};

} // namespace RevisionEngine
