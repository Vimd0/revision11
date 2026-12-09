#pragma once

#include "world/level/block/StepSound.h"

#include <string>

namespace RevisionEngine
{

// Footstep and break sounds for stone.
class StepSoundStone final : public StepSound
{
public:
    StepSoundStone(std::string name, float volume, float pitch);

    std::string stepSoundDir() const override;
};

} // namespace RevisionEngine
