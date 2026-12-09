#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

// Cobweb that slows entities.
class BlockWeb : public Block
{
    friend class Block;
public:
    BlockWeb(int i, int j);

    bool isOpaqueCube() override;
    int getRenderType() override;
    bool renderAsNormalBlock() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    virtual void onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity) override;
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
};

} // namespace RevisionEngine
