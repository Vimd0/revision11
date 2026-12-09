#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Soul sand that slows entities.
class BlockSoulSand : public Block
{
    friend class Block;
public:
    BlockSoulSand(int i, int j);

    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual void onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity) override;
};

} // namespace RevisionEngine
