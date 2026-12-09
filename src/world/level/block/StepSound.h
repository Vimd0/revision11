#pragma once

#include <string>

namespace RevisionEngine
{

// Footstep and place sounds for a block.
class StepSound
{
public:
    StepSound(std::string name, float volume, float pitch);

    virtual ~StepSound() = default;

    virtual float getVolume() const;
    virtual float getPitch() const;
    virtual std::string stepSoundDir() const;
    virtual std::string stepSoundDir2() const;

    const std::string stepSoundName;
    const float stepSoundVolume;
    const float stepSoundPitch;
};

} // namespace RevisionEngine
