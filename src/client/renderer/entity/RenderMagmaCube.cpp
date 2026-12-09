#include "client/renderer/entity/RenderMagmaCube.h"

#include "platform/GL.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/monster/EntityMagmaCube.h"
#include "client/model/ModelMagmaCube.h"

namespace RevisionEngine
{

RenderMagmaCube::RenderMagmaCube() : RenderLiving(new ModelMagmaCube(), 0.25f)
{
}

void RenderMagmaCube::preRenderCallback(EntityLiving* entityliving, float f)
{
    EntityMagmaCube* entitymagmacube = static_cast<EntityMagmaCube*>(entityliving);
    int i = entitymagmacube->getSlimeSize();
    float f1 = (entitymagmacube->prevSquishAmount + (entitymagmacube->squishAmount - entitymagmacube->prevSquishAmount) * f) / ((float)i * 0.5f + 1.0f);
    float f2 = 1.0f / (f1 + 1.0f);
    float f3 = (float)i;
    glScalef(f2 * f3, (1.0f / f2) * f3, f2 * f3);
}

} // namespace RevisionEngine

