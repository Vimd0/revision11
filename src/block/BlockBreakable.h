#pragma once

#include "block/Block.h"

namespace RevisionEngine
{

class BlockBreakable : public Block
{
    friend class Block;
public:
    bool isOpaqueCube() override;

protected:
    BlockBreakable(int i, int j, Material* material, bool flag);

private:
    bool localFlag;
};

} // namespace RevisionEngine
