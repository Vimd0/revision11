#include "client/renderer/entity/RenderWolf.h"

#include "world/entity/animal/EntityWolf.h"
#include "client/model/ModelWolf.h"

namespace RevisionEngine
{

RenderWolf::RenderWolf() : RenderLiving(new ModelWolf(), 0.5f)
{
}

void RenderWolf::renderWolf(EntityWolf* entitywolf, double d, double d1, double d2, float f, float f1)
{
    RenderLiving::doRenderLiving(entitywolf, d, d1, d2, f, f1);
}

float RenderWolf::func_25004_a(EntityWolf* entitywolf, float f)
{
    (void)f;
    return entitywolf->setTailRotation();
}

void RenderWolf::func_25006_b(EntityWolf* entitywolf, float f)
{
    (void)entitywolf;
    (void)f;
}

void RenderWolf::preRenderCallback(EntityLiving* entityliving, float f)
{
    func_25006_b(static_cast<EntityWolf*>(entityliving), f);
}

float RenderWolf::handleRotationFloat(EntityLiving* entityliving, float f)
{
    return func_25004_a(static_cast<EntityWolf*>(entityliving), f);
}

void RenderWolf::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    renderWolf(static_cast<EntityWolf*>(entityliving), d, d1, d2, f, f1);
}

void RenderWolf::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    renderWolf(static_cast<EntityWolf*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine

