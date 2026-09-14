#pragma once

#include "block/StepSound.h"

#include <string>

namespace RevisionEngine
{

class StepSoundStone final : public StepSound
{
public:
    StepSoundStone(std::string name, float volume, float pitch);

    std::string stepSoundDir() const override;
};

} // namespace RevisionEngine
