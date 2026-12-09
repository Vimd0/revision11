#pragma once

#include "client/renderer/entity/RenderLiving.h"

namespace RevisionEngine
{

// Draws a silverfish with its death rotation.
class RenderSilverfish : public RenderLiving
{
public:
    RenderSilverfish();

protected:
    float getDeathMaxRotation(EntityLiving* entityliving) override;
};

} // namespace RevisionEngine
