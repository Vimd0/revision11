#pragma once

#include "block/StepSound.h"

#include <string>

namespace RevisionEngine
{

class StepSoundSand final : public StepSound
{
public:
    StepSoundSand(std::string name, float volume, float pitch);

    std::string stepSoundDir() const override;
};

} // namespace RevisionEngine
