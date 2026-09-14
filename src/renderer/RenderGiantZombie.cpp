#include "renderer/RenderGiantZombie.h"

#include "platform/GL.h"

namespace RevisionEngine
{

RenderGiantZombie::RenderGiantZombie(ModelBase* modelbase, float f, float f1) : RenderLiving(modelbase, f * f1), scale(f1)
{
}

void RenderGiantZombie::preRenderCallback(EntityLiving* entityliving, float f)
{
    (void)entityliving;
    (void)f;
    glScalef(scale, scale, scale);
}

} // namespace RevisionEngine
