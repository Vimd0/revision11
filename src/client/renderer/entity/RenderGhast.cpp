#include "client/renderer/entity/RenderGhast.h"

#include "platform/GL.h"
#include "world/entity/monster/EntityGhast.h"
#include "world/entity/EntityLiving.h"
#include "client/model/ModelGhast.h"
#include "util/EnvironmentMode.h"

namespace RevisionEngine
{

RenderGhast::RenderGhast() : RenderLiving(new ModelGhast(), 0.5f)
{
}

void RenderGhast::preRenderCallback(EntityLiving* entityliving, float f)
{
    EntityGhast* entityghast = static_cast<EntityGhast*>(entityliving);
    if (util::EnvironmentMode::isBeta())
    {
        // Beta keeps the attack squish curve.
        float f1 = ((float)entityghast->prevAttackCounter + ((float)entityghast->field_40117_b - (float)entityghast->prevAttackCounter) * f) / 20.0f;
        if (f1 < 0.0f)
        {
            f1 = 0.0f;
        }
        f1 = 1.0f / (f1 * f1 * f1 * f1 * f1 * 2.0f + 1.0f);
        float f2 = (8.0f + f1) / 2.0f;
        float f3 = (8.0f + 1.0f / f1) / 2.0f;
        glScalef(f3, f2, f3);
    }
    else
    {
        // Non-Beta keeps the default model scale but skips the attack squish.
        glScalef(4.5f, 4.5f, 4.5f);
    }
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

} // namespace RevisionEngine

