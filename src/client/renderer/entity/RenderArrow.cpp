#include "client/renderer/entity/RenderArrow.h"

#include "platform/GL.h"
#include "world/entity/Entity.h"
#include "world/entity/projectile/EntityArrow.h"
#include "client/renderer/Tessellator.h"
#include "util/MathHelper.h"

#include <cmath>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

RenderArrow::RenderArrow()
{
}

void RenderArrow::doRender(Entity* entity, double d, double d1, double d2, float, float f1)
{
    EntityArrow* entityarrow = static_cast<EntityArrow*>(entity);
    loadTexture("/item/arrows.png");

    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    glRotatef(entityarrow->prevRotationYaw + (entityarrow->rotationYaw - entityarrow->prevRotationYaw) * f1 - 90.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(entityarrow->prevRotationPitch + (entityarrow->rotationPitch - entityarrow->prevRotationPitch) * f1, 0.0f, 0.0f, 1.0f);
    Tessellator& tessellator = Tessellator::instance;
    int i = entityarrow->fromEnchantedBow ? 1 : 0;
    float f2 = 0.0f;
    float f3 = 0.5f;
    float f4 = static_cast<float>(0 + i * 10) / 32.0f;
    float f5 = static_cast<float>(5 + i * 10) / 32.0f;
    float f6 = 0.0f;
    float f7 = 0.15625f;
    float f8 = static_cast<float>(5 + i * 10) / 32.0f;
    float f9 = static_cast<float>(10 + i * 10) / 32.0f;
    float f10 = 0.05625f;
    glEnable(32826);
    float f11 = static_cast<float>(entityarrow->getArrowShake()) - f1;
    if (f11 > 0.0f)
    {
        float f12 = -MathHelper::sin(f11 * 3.0f) * f11;
        glRotatef(f12, 0.0f, 0.0f, 1.0f);
    }
    glRotatef(45.0f, 1.0f, 0.0f, 0.0f);
    glScalef(f10, f10, f10);
    glTranslatef(-4.0f, 0.0f, 0.0f);
    glNormal3f(f10, 0.0f, 0.0f);
    tessellator.startDrawingQuads();
    tessellator.setBrightness(entityarrow->getEntityBrightnessForRender(f1));
    tessellator.addVertexWithUV(-7.0, -2.0, -2.0, f6, f8);
    tessellator.addVertexWithUV(-7.0, -2.0, 2.0, f7, f8);
    tessellator.addVertexWithUV(-7.0, 2.0, 2.0, f7, f9);
    tessellator.addVertexWithUV(-7.0, 2.0, -2.0, f6, f9);
    tessellator.draw();
    glNormal3f(-f10, 0.0f, 0.0f);
    tessellator.startDrawingQuads();
    tessellator.setBrightness(entityarrow->getEntityBrightnessForRender(f1));
    tessellator.addVertexWithUV(-7.0, 2.0, -2.0, f6, f8);
    tessellator.addVertexWithUV(-7.0, 2.0, 2.0, f7, f8);
    tessellator.addVertexWithUV(-7.0, -2.0, 2.0, f7, f9);
    tessellator.addVertexWithUV(-7.0, -2.0, -2.0, f6, f9);
    tessellator.draw();
    for (int j = 0; j < 4; j++)
    {
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glNormal3f(0.0f, 0.0f, f10);
        tessellator.startDrawingQuads();
        tessellator.setBrightness(entityarrow->getEntityBrightnessForRender(f1));
        tessellator.addVertexWithUV(-8.0, -2.0, 0.0, f2, f4);
        tessellator.addVertexWithUV(8.0, -2.0, 0.0, f3, f4);
        tessellator.addVertexWithUV(8.0, 2.0, 0.0, f3, f5);
        tessellator.addVertexWithUV(-8.0, 2.0, 0.0, f2, f5);
        tessellator.draw();
    }
    glDisable(32826);
    glPopMatrix();
}

} // namespace RevisionEngine

