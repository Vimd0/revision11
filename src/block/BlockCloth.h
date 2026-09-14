#pragma once

#include "block/Block.h"

namespace RevisionEngine
{

class BlockCloth : public Block
{
    friend class Block;
public:
    BlockCloth();

    int getBlockTextureFromSideAndMetadata(int i, int j) override;

    static int getBlockFromDye(int i);
    static int getDyeFromBlock(int i);

protected:
    int damageDropped(int i) override;
};

} // namespace RevisionEngine
