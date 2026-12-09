#include "client/renderer/entity/RenderChicken.h"

#include "world/entity/animal/EntityChicken.h"
#include "client/model/ModelBase.h"
#include "client/model/ModelChicken.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

RenderChicken::RenderChicken() : RenderLiving(new ModelChicken(), 0.3f)
{
}

void RenderChicken::renderChicken(EntityChicken* entitychicken, double d, double d1, double d2, float f, float f1)
{
    RenderLiving::doRenderLiving(entitychicken, d, d1, d2, f, f1);
}

float RenderChicken::getWingRotation(EntityChicken* entitychicken, float f)
{
    float f1 = entitychicken->field_756_e + (entitychicken->field_752_b - entitychicken->field_756_e) * f;
    float f2 = entitychicken->prevDestPos + (entitychicken->destPos - entitychicken->prevDestPos) * f;
    return (MathHelper::sin(f1) + 1.0f) * f2;
}

float RenderChicken::handleRotationFloat(EntityLiving* entityliving, float f)
{
    return getWingRotation(static_cast<EntityChicken*>(entityliving), f);
}

void RenderChicken::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    renderChicken(static_cast<EntityChicken*>(entityliving), d, d1, d2, f, f1);
}

void RenderChicken::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    renderChicken(static_cast<EntityChicken*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine
