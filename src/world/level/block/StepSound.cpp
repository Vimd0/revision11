#include "world/level/block/StepSound.h"

#include <utility>

namespace RevisionEngine
{

StepSound::StepSound(std::string name, float volume, float pitch) : stepSoundName(std::move(name)), stepSoundVolume(volume), stepSoundPitch(pitch)
{
}

float StepSound::getVolume() const
{
    return stepSoundVolume;
}

float StepSound::getPitch() const
{
    return stepSoundPitch;
}

std::string StepSound::stepSoundDir() const
{
    return std::string("step.") + stepSoundName;
}

std::string StepSound::stepSoundDir2() const
{
    return std::string("step.") + stepSoundName;
}

} // namespace RevisionEngine
