#include "client/renderer/entity/RenderGiantZombie.h"

#include "world/entity/monster/EntityGiantZombie.h"
#include "platform/GL.h"

namespace RevisionEngine
{

EntityGiantZombie* RenderGiantZombie::entityGiant = nullptr;

RenderGiantZombie::RenderGiantZombie(ModelBase* modelbase, float f, float f1) : RenderLiving(modelbase, f * f1), scale(f1)
{
}

void RenderGiantZombie::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    entityGiant = dynamic_cast<EntityGiantZombie*>(entity);
    RenderLiving::doRender(entity, d, d1, d2, f, f1);
}

void RenderGiantZombie::preRenderCallback(EntityLiving* entityliving, float f)
{
    (void)entityliving;
    (void)f;
    glScalef(scale, scale, scale);
}

} // namespace RevisionEngine
