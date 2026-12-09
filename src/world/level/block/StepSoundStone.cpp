#include "world/level/block/StepSoundStone.h"

#include <utility>

namespace RevisionEngine
{

StepSoundStone::StepSoundStone(std::string name, float volume, float pitch) : StepSound(std::move(name), volume, pitch)
{
}

std::string StepSoundStone::stepSoundDir() const
{
    return "random.glass";
}

} // namespace RevisionEngine
