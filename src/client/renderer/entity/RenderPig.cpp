#include "client/renderer/entity/RenderPig.h"

#include "world/entity/animal/EntityPig.h"
#include "client/model/ModelBase.h"
#include "client/model/ModelPig.h"

namespace RevisionEngine
{

RenderPig::RenderPig() : RenderLiving(new ModelPig(), 0.7f)
{
    setRenderPassModel(new ModelPig(0.5f));
}

int RenderPig::renderSaddledPig(EntityPig* entitypig, int i, float f)
{
    (void)f;
    loadTexture("/mob/saddle.png");
    return (i != 0 || !entitypig->getSaddled()) ? -1 : 1;
}

void RenderPig::func_40286_a(EntityPig* entitypig, double d, double d1, double d2, float f, float f1)
{
    RenderLiving::doRenderLiving(entitypig, d, d1, d2, f, f1);
}

int RenderPig::shouldRenderPass(EntityLiving* entityliving, int i, float f)
{
    return renderSaddledPig(static_cast<EntityPig*>(entityliving), i, f);
}

void RenderPig::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    func_40286_a(static_cast<EntityPig*>(entityliving), d, d1, d2, f, f1);
}

void RenderPig::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    func_40286_a(static_cast<EntityPig*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine

