#include "world/level/block/StepSoundSand.h"

#include <utility>

namespace RevisionEngine
{

StepSoundSand::StepSoundSand(std::string name, float volume, float pitch) : StepSound(std::move(name), volume, pitch)
{
}

std::string StepSoundSand::stepSoundDir() const
{
    return "step.gravel";
}

} // namespace RevisionEngine
