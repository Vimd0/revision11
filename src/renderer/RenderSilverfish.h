#pragma once

#include "renderer/RenderLiving.h"

namespace RevisionEngine
{

class RenderSilverfish : public RenderLiving
{
public:
    RenderSilverfish();

protected:
    float getDeathMaxRotation(EntityLiving* entityliving) override;
};

} // namespace RevisionEngine
