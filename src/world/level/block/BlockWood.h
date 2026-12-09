#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Wood planks with species metadata.
class BlockWood : public Block
{
public:
    explicit BlockWood(int i);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int damageDropped(int i) override;
};

} // namespace RevisionEngine
