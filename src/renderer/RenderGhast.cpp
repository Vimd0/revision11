#include "renderer/RenderGhast.h"

#include "platform/GL.h"
#include "entity/EntityGhast.h"
#include "entity/EntityLiving.h"
#include "renderer/ModelGhast.h"

namespace RevisionEngine
{

RenderGhast::RenderGhast() : RenderLiving(new ModelGhast(), 0.5f)
{
}

void RenderGhast::preRenderCallback(EntityLiving* entityliving, float f)
{
    EntityGhast* entityghast = static_cast<EntityGhast*>(entityliving);
    float f1 = ((float)entityghast->prevAttackCounter + ((float)entityghast->field_40117_b - (float)entityghast->prevAttackCounter) * f) / 20.0f;
    if (f1 < 0.0f)
    {
        f1 = 0.0f;
    }
    f1 = 1.0f / (f1 * f1 * f1 * f1 * f1 * 2.0f + 1.0f);
    float f2 = (8.0f + f1) / 2.0f;
    float f3 = (8.0f + 1.0f / f1) / 2.0f;
    glScalef(f3, f2, f3);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

} // namespace RevisionEngine

