#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Log with wood species metadata.
class BlockLog : public Block
{
    friend class Block;
public:
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;

protected:
    BlockLog(int i);
    int damageDropped(int i) override;
};

} // namespace RevisionEngine
