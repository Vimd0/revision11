#include "client/renderer/entity/RenderPainting.h"

#include "platform/GL.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityPainting.h"
#include "client/renderer/entity/EnumArt.h"
#include "client/renderer/OpenGlHelper.h"
#include "client/renderer/entity/RenderManager.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

RenderPainting::RenderPainting()
{
    shadowSize = 0.0f;
}

void RenderPainting::doRender(Entity* entity, double d, double d1, double d2, float f, float f1)
{
    (void)f1;
    EntityPainting* entitypainting = dynamic_cast<EntityPainting*>(entity);
    if (!entitypainting) return;

    glPushMatrix();
    glTranslatef(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2));
    glRotatef(f, 0.0f, 1.0f, 0.0f);
    glEnable(32826);
    loadTexture("/art/kz.png");
    EnumArt enumart = entitypainting->art;
    float f2 = 0.0625f;
    glScalef(f2, f2, f2);
    func_159_a(entitypainting, enumArtSizeX(enumart), enumArtSizeY(enumart), enumArtOffsetX(enumart), enumArtOffsetY(enumart));
    glDisable(32826);
    glPopMatrix();
}

void RenderPainting::func_159_a(EntityPainting* entitypainting, int i, int j, int k, int l)
{
    float f = (float)(-i) / 2.0f;
    float f1 = (float)(-j) / 2.0f;
    float f2 = -0.5f;
    float f3 = 0.5f;
    for (int i1 = 0; i1 < i / 16; i1++)
    {
        for (int j1 = 0; j1 < j / 16; j1++)
        {
            float f4 = f + (float)((i1 + 1) * 16);
            float f5 = f + (float)(i1 * 16);
            float f6 = f1 + (float)((j1 + 1) * 16);
            float f7 = f1 + (float)(j1 * 16);
            func_160_a(entitypainting, (f4 + f5) / 2.0f, (f6 + f7) / 2.0f);
            float f8 = (float)((k + i) - i1 * 16) / 256.0f;
            float f9 = (float)((k + i) - (i1 + 1) * 16) / 256.0f;
            float f10 = (float)((l + j) - j1 * 16) / 256.0f;
            float f11 = (float)((l + j) - (j1 + 1) * 16) / 256.0f;
            float f12 = 0.75f;
            float f13 = 0.8125f;
            float f14 = 0.0f;
            float f15 = 0.0625f;
            float f16 = 0.75f;
            float f17 = 0.8125f;
            float f18 = 0.001953125f;
            float f19 = 0.001953125f;
            float f20 = 0.7519531f;
            float f21 = 0.7519531f;
            float f22 = 0.0f;
            float f23 = 0.0625f;
            Tessellator& tessellator = Tessellator::instance;
            tessellator.startDrawingQuads();
            tessellator.setNormal(0.0f, 0.0f, -1.0f);
            tessellator.addVertexWithUV(f4, f7, f2, f9, f10);
            tessellator.addVertexWithUV(f5, f7, f2, f8, f10);
            tessellator.addVertexWithUV(f5, f6, f2, f8, f11);
            tessellator.addVertexWithUV(f4, f6, f2, f9, f11);
            tessellator.setNormal(0.0f, 0.0f, 1.0f);
            tessellator.addVertexWithUV(f4, f6, f3, f12, f14);
            tessellator.addVertexWithUV(f5, f6, f3, f13, f14);
            tessellator.addVertexWithUV(f5, f7, f3, f13, f15);
            tessellator.addVertexWithUV(f4, f7, f3, f12, f15);
            tessellator.setNormal(0.0f, 1.0f, 0.0f);
            tessellator.addVertexWithUV(f4, f6, f2, f16, f18);
            tessellator.addVertexWithUV(f5, f6, f2, f17, f18);
            tessellator.addVertexWithUV(f5, f6, f3, f17, f19);
            tessellator.addVertexWithUV(f4, f6, f3, f16, f19);
            tessellator.setNormal(0.0f, -1.0f, 0.0f);
            tessellator.addVertexWithUV(f4, f7, f3, f16, f18);
            tessellator.addVertexWithUV(f5, f7, f3, f17, f18);
            tessellator.addVertexWithUV(f5, f7, f2, f17, f19);
            tessellator.addVertexWithUV(f4, f7, f2, f16, f19);
            tessellator.setNormal(-1.0f, 0.0f, 0.0f);
            tessellator.addVertexWithUV(f4, f6, f3, f21, f22);
            tessellator.addVertexWithUV(f4, f7, f3, f21, f23);
            tessellator.addVertexWithUV(f4, f7, f2, f20, f23);
            tessellator.addVertexWithUV(f4, f6, f2, f20, f22);
            tessellator.setNormal(1.0f, 0.0f, 0.0f);
            tessellator.addVertexWithUV(f5, f6, f2, f21, f22);
            tessellator.addVertexWithUV(f5, f7, f2, f21, f23);
            tessellator.addVertexWithUV(f5, f7, f3, f20, f23);
            tessellator.addVertexWithUV(f5, f6, f3, f20, f22);
            tessellator.draw();
        }
    }
}

void RenderPainting::func_160_a(EntityPainting* entitypainting, float f, float f1)
{
    int i = RevisionEngine::util::MathHelper::floor_double(entitypainting->posX);
    int j = RevisionEngine::util::MathHelper::floor_double(entitypainting->posY + (double)(f1 / 16.0f));
    int k = RevisionEngine::util::MathHelper::floor_double(entitypainting->posZ);
    if (entitypainting->getDirection() == 0)
    {
        i = RevisionEngine::util::MathHelper::floor_double(entitypainting->posX + (double)(f / 16.0f));
    }
    if (entitypainting->getDirection() == 1)
    {
        k = RevisionEngine::util::MathHelper::floor_double(entitypainting->posZ - (double)(f / 16.0f));
    }
    if (entitypainting->getDirection() == 2)
    {
        i = RevisionEngine::util::MathHelper::floor_double(entitypainting->posX - (double)(f / 16.0f));
    }
    if (entitypainting->getDirection() == 3)
    {
        k = RevisionEngine::util::MathHelper::floor_double(entitypainting->posZ + (double)(f / 16.0f));
    }
    int l = renderManager->worldObj->getLightBrightnessForSkyBlocks(i, j, k, 0);
    int i1 = l % 0x10000;
    int j1 = l / 0x10000;
    OpenGlHelper::setLightmapTextureCoords(OpenGlHelper::lightmapEnabled, static_cast<float>(i1), static_cast<float>(j1));
    glColor3f(1.0f, 1.0f, 1.0f);
}

} // namespace RevisionEngine

