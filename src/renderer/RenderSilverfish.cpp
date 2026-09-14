#include "renderer/RenderSilverfish.h"

#include "renderer/ModelSilverfish.h"

namespace RevisionEngine
{

RenderSilverfish::RenderSilverfish() : RenderLiving(new ModelSilverfish(), 0.3f)
{
}

float RenderSilverfish::getDeathMaxRotation(EntityLiving*)
{
    return 180.0f;
}

} // namespace RevisionEngine
