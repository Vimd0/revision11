#include "client/renderer/entity/RenderSpider.h"

#include "platform/GL.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/monster/EntitySpider.h"
#include "client/model/ModelSpider.h"
#include "client/renderer/OpenGlHelper.h"

namespace RevisionEngine
{

RenderSpider::RenderSpider() : RenderLiving(new ModelSpider(), 1.0f)
{
    setRenderPassModel(new ModelSpider());
}

int RenderSpider::shouldRenderPass(EntityLiving* entityliving, int i, float f)
{
    (void)f;
    if (i != 0)
    {
        return -1;
    }
    (void)entityliving;
    loadTexture("/mob/spider_eyes.png");
    glEnable(3042);
    glDisable(3008);
    glBlendFunc(1, 1);
    int j = 61680;
    int k = j % 0x10000;
    int l = j / 0x10000;
    OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, static_cast<float>(k) / 1.0f, static_cast<float>(l) / 1.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    return 1;
}

void RenderSpider::preRenderCallback(EntityLiving* entityliving, float f)
{
    (void)f;
    float f1 = static_cast<EntitySpider*>(entityliving)->spiderScaleAmount();
    glScalef(f1, f1, f1);
}

float RenderSpider::getDeathMaxRotation(EntityLiving* entityliving)
{
    (void)entityliving;
    return 180.0f;
}

} // namespace RevisionEngine
