#pragma once

#include "block/Block.h"

namespace RevisionEngine
{

class BlockWood : public Block
{
public:
    explicit BlockWood(int i);

    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int damageDropped(int i) override;
};

} // namespace RevisionEngine
