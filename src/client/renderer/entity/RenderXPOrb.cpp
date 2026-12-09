#include "client/renderer/entity/RenderXPOrb.h"

#include "platform/GL.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityXPOrb.h"
#include "client/renderer/OpenGlHelper.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/renderer/Tessellator.h"
#include "util/MathHelper.h"

#include <cmath>

namespace RevisionEngine
{

RenderXPOrb::RenderXPOrb()
{
    shadowSize = 0.15f;
    shadowOpaque = 0.75f;
}

void RenderXPOrb::doRender(Entity* entity, double d, double d1, double d2, float, float f1)
{
    EntityXPOrb* xpOrb = static_cast<EntityXPOrb*>(entity);
    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    // GLES1 cannot feed vertex colours into GL_COLOR_MATERIAL, so the lit
    // entity pass would tint the orb with the previous entity's material.
    const bool lightingEnabled = glIsEnabled(2896) != 0;
    if (lightingEnabled)
    {
        glDisable(2896);
    }
    glEnable(32826);
    int i = xpOrb->getTextureByXP();
    loadTexture("/item/xporb.png");
    Tessellator& tessellator = Tessellator::instance;
    float f2 = static_cast<float>((i % 4) * 16 + 0) / 64.0f;
    float f3 = static_cast<float>((i % 4) * 16 + 16) / 64.0f;
    float f4 = static_cast<float>((i / 4) * 16 + 0) / 64.0f;
    float f5 = static_cast<float>((i / 4) * 16 + 16) / 64.0f;
    float f6 = 1.0f;
    float f7 = 0.5f;
    float f8 = 0.25f;
    float f9 = static_cast<float>(xpOrb->getEntityBrightnessForRender(f1));
    float f10 = std::fmod(f9, 65536.0f);
    float ja = f9 / 65536.0f;
    OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, f10 / 1.0f, ja / 1.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    f9 = 255.0f;
    f10 = (static_cast<float>(xpOrb->xpColor) + f1) / 2.0f;
    int j = static_cast<int>((RevisionEngine::util::MathHelper::sin(f10 + 0.0f) + 1.0f) * 0.5f * f9);
    int k = static_cast<int>(f9);
    int l = static_cast<int>((RevisionEngine::util::MathHelper::sin(f10 + 4.18879f) + 1.0f) * 0.1f * f9);
    int i1 = j << 16 | k << 8 | l;
    glRotatef(180.0f - renderManager->playerViewY, 0.0f, 1.0f, 0.0f);
    glRotatef(-renderManager->playerViewX, 1.0f, 0.0f, 0.0f);
    float f11 = 0.3f;
    glScalef(f11, f11, f11);
    tessellator.startDrawingQuads();
    tessellator.setColorRGBA_I(i1, 255);
    tessellator.setNormal(0.0f, 1.0f, 0.0f);
    tessellator.addVertexWithUV(0.0 - f7, 0.0 - f8, 0.0, f2, f5);
    tessellator.addVertexWithUV(f6 - f7, 0.0 - f8, 0.0, f3, f5);
    tessellator.addVertexWithUV(f6 - f7, 1.0 - f8, 0.0, f3, f4);
    tessellator.addVertexWithUV(0.0 - f7, 1.0 - f8, 0.0, f2, f4);
    tessellator.draw();
    glDisable(32826);
    if (lightingEnabled)
    {
        glEnable(2896);
    }
    glPopMatrix();
}

} // namespace RevisionEngine