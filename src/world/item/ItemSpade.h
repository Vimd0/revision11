#pragma once

#include "world/item/ItemTool.h"

#include <vector>

namespace RevisionEngine
{

// Shovel that digs dirt, sand, gravel and snow.
class ItemSpade : public ItemTool
{
public:
    ItemSpade(int i, EnumToolMaterial enumtoolmaterial);

    bool canHarvestBlock(Block* block) override;

private:
    static std::vector<Block*> blocksEffectiveAgainst;
};

} // namespace RevisionEngine
