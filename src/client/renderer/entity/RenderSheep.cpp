#include "client/renderer/entity/RenderSheep.h"

#include "platform/GL.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/animal/EntitySheep.h"
#include "client/model/ModelBase.h"

namespace RevisionEngine
{

RenderSheep::RenderSheep(ModelBase* modelbase, ModelBase* modelbase1, float f) : RenderLiving(modelbase, f)
{
    setRenderPassModel(modelbase1);
}

int RenderSheep::setWoolColorAndRender(EntitySheep* entitysheep, int i, float f)
{
    (void)f;
    if (i == 0 && !entitysheep->getSheared())
    {
        loadTexture("/mob/sheep_fur.png");
        float f1 = 1.0f;
        int j = entitysheep->getFleeceColor();
        glColor3f(f1 * EntitySheep::fleeceColorTable[j][0], f1 * EntitySheep::fleeceColorTable[j][1], f1 * EntitySheep::fleeceColorTable[j][2]);
        return 1;
    }
    return -1;
}

void RenderSheep::func_40271_a(EntitySheep* entitysheep, double d, double d1, double d2, float f, float f1)
{
    RenderLiving::doRenderLiving(entitysheep, d, d1, d2, f, f1);
}

int RenderSheep::shouldRenderPass(EntityLiving* entityliving, int i, float f)
{
    return setWoolColorAndRender(static_cast<EntitySheep*>(entityliving), i, f);
}

void RenderSheep::doRenderLiving(EntityLiving* entityliving, double d, double d1, double d2, float f, float f1)
{
    func_40271_a(static_cast<EntitySheep*>(entityliving), d, d1, d2, f, f1);
}

void RenderSheep::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    func_40271_a(static_cast<EntitySheep*>(entity), d, d1, d2, f, f1);
}

} // namespace RevisionEngine

