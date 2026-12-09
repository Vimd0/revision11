#include "client/renderer/entity/RenderSlime.h"

#include "platform/GL.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/monster/EntitySlime.h"
#include "client/model/ModelSlime.h"

namespace RevisionEngine
{

RenderSlime::RenderSlime() : RenderLiving(new ModelSlime(16), 0.25f)
{
    renderPassModel = new ModelSlime(0);
}

void RenderSlime::preRenderCallback(EntityLiving* entityliving, float f)
{
    EntitySlime* entityslime = static_cast<EntitySlime*>(entityliving);
    int i = entityslime->getSlimeSize();
    float f1 = (entityslime->prevSquishAmount + (entityslime->squishAmount - entityslime->prevSquishAmount) * f) / ((float)i * 0.5f + 1.0f);
    float f2 = 1.0f / (f1 + 1.0f);
    float f3 = (float)i;
    glScalef(f2 * f3, (1.0f / f2) * f3, f2 * f3);
}

int RenderSlime::shouldRenderPass(EntityLiving* entityliving, int i, float f)
{
    (void)entityliving;
    (void)f;
    if (i == 0)
    {
        setRenderPassModel(renderPassModel);
        glEnable(2977);
        glEnable(3042);
        glBlendFunc(770, 771);
        return 1;
    }
    if (i == 1)
    {
        glDisable(3042);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }
    return -1;
}

} // namespace RevisionEngine
