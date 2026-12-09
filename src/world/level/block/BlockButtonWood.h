#pragma once

#include "world/level/block/BlockButton.h"

namespace RevisionEngine
{

// Wooden button that sends a short redstone pulse.
class BlockButtonWood : public BlockButton
{
public:
    explicit BlockButtonWood(int i);

    int getBlockTextureFromSide(int i) override;
    int tickRate() override;

protected:
    const char* getClickSound() const override;
};

} // namespace RevisionEngine
