#include "client/renderer/entity/RenderCreeper.h"

#include "platform/GL.h"
#include "world/entity/monster/EntityCreeper.h"
#include "world/entity/EntityLiving.h"
#include "client/model/ModelBase.h"
#include "client/model/ModelCreeper.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

RenderCreeper::RenderCreeper() : RenderLiving(new ModelCreeper(), 0.5f), field_27008_a(new ModelCreeper(2.0f))
{
}

void RenderCreeper::updateCreeperScale(EntityCreeper* entitycreeper, float f)
{
    float f1 = setCreeperFlashTime(entitycreeper, f);
    float f2 = 1.0f + MathHelper::sin(f1 * 100.0f) * f1 * 0.01f;
    if (f1 < 0.0f)
    {
        f1 = 0.0f;
    }
    if (f1 > 1.0f)
    {
        f1 = 1.0f;
    }
    f1 *= f1;
    f1 *= f1;
    float f3 = (1.0f + f1 * 0.4f) * f2;
    float f4 = (1.0f + f1 * 0.1f) / f2;
    glScalef(f3, f4, f3);
}

int RenderCreeper::updateCreeperColorMultiplier(EntityCreeper* entitycreeper, float f, float f1)
{
    (void)f;
    float f2 = setCreeperFlashTime(entitycreeper, f1);
    if (static_cast<int>(f2 * 10.0f) % 2 == 0)
    {
        return 0;
    }
    int i = static_cast<int>(f2 * 0.2f * 255.0f);
    if (i < 0)
    {
        i = 0;
    }
    if (i > 255)
    {
        i = 255;
    }
    const unsigned char c = 0xFF;
    const unsigned char c1 = 0xFF;
    const unsigned char c2 = 0xFF;
    return i << 24 | c << 16 | c1 << 8 | c2;
}

int RenderCreeper::func_27006_a(EntityCreeper* entitycreeper, int i, float f)
{
    if (getPowered(entitycreeper))
    {
        if (i == 1)
        {
            float f1 = static_cast<float>(entitycreeper->ticksExisted) + f;
            loadTexture("/armor/power.png");
            glMatrixMode(5890);
            glLoadIdentity();
            float f2 = f1 * 0.01f;
            float f3 = f1 * 0.01f;
            glTranslatef(f2, f3, 0.0f);
            setRenderPassModel(field_27008_a);
            glMatrixMode(5888);
            glEnable(3042);
            float f4 = 0.5f;
            glColor4f(f4, f4, f4, 1.0f);
            glDisable(2896);
            glBlendFunc(1, 1);
            return 1;
        }
        if (i == 2)
        {
            glMatrixMode(5890);
            glLoadIdentity();
            glMatrixMode(5888);
            glEnable(2896);
            glDisable(3042);
        }
    }
    return -1;
}

int RenderCreeper::func_27007_b(EntityCreeper* entitycreeper, int i, float f)
{
    (void)entitycreeper;
    (void)i;
    (void)f;
    return -1;
}

float RenderCreeper::setCreeperFlashTime(EntityCreeper* entitycreeper, float f)
{
    return entitycreeper->getFlashTime(f);
}

bool RenderCreeper::getPowered(EntityCreeper* entitycreeper)
{
    return entitycreeper->getPowered();
}

void RenderCreeper::preRenderCallback(EntityLiving* entityliving, float f)
{
    updateCreeperScale(static_cast<EntityCreeper*>(entityliving), f);
}

int RenderCreeper::getColorMultiplier(EntityLiving* entityliving, float f, float f1)
{
    return updateCreeperColorMultiplier(static_cast<EntityCreeper*>(entityliving), f, f1);
}

int RenderCreeper::shouldRenderPass(EntityLiving* entityliving, int i, float f)
{
    return func_27006_a(static_cast<EntityCreeper*>(entityliving), i, f);
}

int RenderCreeper::inheritRenderPass(EntityLiving* entityliving, int i, float f)
{
    return func_27007_b(static_cast<EntityCreeper*>(entityliving), i, f);
}

} // namespace RevisionEngine
