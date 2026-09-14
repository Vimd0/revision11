#include "renderer/RenderCow.h"

#include "entity/EntityCow.h"
#include "renderer/ModelBase.h"
#include "renderer/ModelCow.h"

namespace RevisionEngine
{

RenderCow::RenderCow() : RenderLiving(new ModelCow(), 0.7f)
{
}

void RenderCow::renderCow(EntityCow* entitycow, double d, double d1, double d2, float f, float f1)
{
    RenderLiving::doRenderLiving(entitycow, d, d1, d2, f, f1);
}

void RenderCow::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    renderCow(static_cast<EntityCow*>(entityliving), d, d1, d2, f, f1);
}

void RenderCow::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    renderCow(static_cast<EntityCow*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine

