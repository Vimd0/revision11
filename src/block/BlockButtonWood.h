#pragma once

#include "block/BlockButton.h"

namespace RevisionEngine
{

class BlockButtonWood : public BlockButton
{
public:
    explicit BlockButtonWood(int i);

    int getBlockTextureFromSide(int i) override;
    int tickRate() override;
};

} // namespace RevisionEngine
