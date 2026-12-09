#pragma once

#include "world/level/block/StepSound.h"

#include <string>

namespace RevisionEngine
{

// Footstep and break sounds for sand.
class StepSoundSand final : public StepSound
{
public:
    StepSoundSand(std::string name, float volume, float pitch);

    std::string stepSoundDir() const override;
};

} // namespace RevisionEngine
