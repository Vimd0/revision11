#include "client/renderer/entity/RenderEndPortal.h"

#include "platform/GL.h"
#include "client/renderer/culling/ActiveRenderInfo.h"
#include "client/renderer/GLAllocation.h"
#include "client/renderer/Tessellator.h"
#include "world/level/block/entity/TileEntityEndPortal.h"
#include "client/renderer/tileentity/TileEntityRenderer.h"
#include "util/Random.h"

#include <chrono>

namespace RevisionEngine
{

namespace
{

std::int64_t currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

} // namespace

RenderEndPortal::RenderEndPortal()
{
    field_40448_a = GLAllocation::createDirectFloatBuffer(16);
}

void RenderEndPortal::func_40446_a(TileEntityEndPortal* tileentityendportal, double d, double d1, double d2, float f)
{
    (void)tileentityendportal;
    (void)f;
    float f1 = static_cast<float>(tileEntityRenderer->playerX);
    float f2 = static_cast<float>(tileEntityRenderer->playerY);
    float f3 = static_cast<float>(tileEntityRenderer->playerZ);
    glDisable(2896);
    RevisionEngine::util::Random* random = new RevisionEngine::util::Random(31100LL);
    float f4 = 0.75f;
    for (int i = 0; i < 16; i++)
    {
        glPushMatrix();
        float f5 = 16.0f - static_cast<float>(i);
        float f6 = 0.0625f;
        float f7 = 1.0f / (f5 + 1.0f);
        if (i == 0)
        {
            bindTextureByName("/misc/tunnel.png");
            f7 = 0.1f;
            f5 = 65.0f;
            f6 = 0.125f;
            glEnable(3042);
            glBlendFunc(770, 771);
        }
        if (i == 1)
        {
            bindTextureByName("/misc/particlefield.png");
            glEnable(3042);
            glBlendFunc(1, 1);
            f6 = 0.5f;
        }
        float f8 = static_cast<float>(-(d1 + static_cast<double>(f4)));
        float f9 = f8 + ActiveRenderInfo::objectY;
        float f10 = f8 + f5 + ActiveRenderInfo::objectY;
        float f11 = f9 / f10;
        f11 = static_cast<float>(d1 + static_cast<double>(f4)) + f11;
        glTranslatef(f1, f11, f3);
        glTexGeni(8192, 9472, 9217);
        glTexGeni(8193, 9472, 9217);
        glTexGeni(8194, 9472, 9217);
        glTexGeni(8195, 9472, 9216);
        RevisionEngine::platform::glTexGen(8192, 9473, func_40447_a(1.0f, 0.0f, 0.0f, 0.0f));
        RevisionEngine::platform::glTexGen(8193, 9473, func_40447_a(0.0f, 0.0f, 1.0f, 0.0f));
        RevisionEngine::platform::glTexGen(8194, 9473, func_40447_a(0.0f, 0.0f, 0.0f, 1.0f));
        RevisionEngine::platform::glTexGen(8195, 9474, func_40447_a(0.0f, 1.0f, 0.0f, 0.0f));
        glEnable(3168);
        glEnable(3169);
        glEnable(3170);
        glEnable(3171);
        glPopMatrix();
        glMatrixMode(5890);
        glPushMatrix();
        glLoadIdentity();
        glTranslatef(0.0f, static_cast<float>(currentTimeMillis() % 0xaae60LL) / 700000.0f, 0.0f);
        glScalef(f6, f6, f6);
        glTranslatef(0.5f, 0.5f, 0.0f);
        glRotatef(static_cast<float>(i * i * 4321 + i * 9) * 2.0f, 0.0f, 0.0f, 1.0f);
        glTranslatef(-0.5f, -0.5f, 0.0f);
        glTranslatef(-f1, -f3, -f2);
        f9 = f8 + ActiveRenderInfo::objectY;
        glTranslatef((ActiveRenderInfo::objectX * f5) / f9, (ActiveRenderInfo::objectZ * f5) / f9, -f2);
        Tessellator& tessellator = Tessellator::instance;
        tessellator.startDrawingQuads();
        f11 = random->nextFloat() * 0.5f + 0.1f;
        float f12 = random->nextFloat() * 0.5f + 0.4f;
        float f13 = random->nextFloat() * 0.5f + 0.5f;
        if (i == 0)
        {
            f11 = f12 = f13 = 1.0f;
        }
        tessellator.setColorRGBA_F(f11 * f7, f12 * f7, f13 * f7, 1.0f);
        tessellator.addVertex(d, d1 + static_cast<double>(f4), d2);
        tessellator.addVertex(d, d1 + static_cast<double>(f4), d2 + 1.0);
        tessellator.addVertex(d + 1.0, d1 + static_cast<double>(f4), d2 + 1.0);
        tessellator.addVertex(d + 1.0, d1 + static_cast<double>(f4), d2);
        tessellator.draw();
        glPopMatrix();
        glMatrixMode(5888);
    }

    glDisable(3042);
    glDisable(3168);
    glDisable(3169);
    glDisable(3170);
    glDisable(3171);
    glEnable(2896);
}

RevisionEngine::platform::GLFloatBuffer& RenderEndPortal::func_40447_a(float f, float f1, float f2, float f3)
{
    field_40448_a.clear();
    field_40448_a.put(f);
    field_40448_a.put(f1);
    field_40448_a.put(f2);
    field_40448_a.put(f3);
    field_40448_a.flip();
    return field_40448_a;
}

void RenderEndPortal::renderTileEntityAt(TileEntity* tileentity, double d, double d1, double d2, float f)
{
    func_40446_a(static_cast<TileEntityEndPortal*>(tileentity), d, d1, d2, f);
}

} // namespace RevisionEngine

