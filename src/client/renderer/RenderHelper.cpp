#include "client/renderer/RenderHelper.h"

#include "client/renderer/GLAllocation.h"

#include "platform/GL.h"
#include "world/phys/Vec3D.h"

namespace RevisionEngine
{

RevisionEngine::platform::GLFloatBuffer RenderHelper::colorBuffer = GLAllocation::createDirectFloatBuffer(16);
bool RenderHelper::guiItemShading = false;
bool RenderHelper::hudAlphaBlendActive = false;
float RenderHelper::hudAlphaValue = 1.0f;

RenderHelper::RenderHelper()
{
}

void RenderHelper::disableStandardItemLighting()
{
    glDisable(2896);
    glDisable(16384);
    glDisable(16385);
    glDisable(2903);
}

void RenderHelper::enableStandardItemLighting(bool directionalShading)
{
    glEnable(2896);
    glEnable(16384);
    glEnable(16385);
    glEnable(2903);
    glColorMaterial(1032, 5634);
    // When directional shading is disabled the two lights' diffuse terms are
    // zeroed and the light-model ambient is raised so that entities are lit
    // uniformly (flat) at full brightness while still passing through the colour material.
    float f = directionalShading ? 0.4f : 1.0f;
    float f1 = directionalShading ? 0.6f : 0.0f;
    float f2 = 0.0f;
    RevisionEngine::util::Vec3D* vec3d = RevisionEngine::util::Vec3D::createVector(0.20000000298023224, 1.0, -0.69999998807907104)->normalize();
    RevisionEngine::platform::glLight(16384, 4611, setColorBuffer(vec3d->xCoord, vec3d->yCoord, vec3d->zCoord, 0.0));
    RevisionEngine::platform::glLight(16384, 4609, setColorBuffer(f1, f1, f1, 1.0f));
    RevisionEngine::platform::glLight(16384, 4608, setColorBuffer(0.0f, 0.0f, 0.0f, 1.0f));
    RevisionEngine::platform::glLight(16384, 4610, setColorBuffer(f2, f2, f2, 1.0f));
    vec3d = RevisionEngine::util::Vec3D::createVector(-0.20000000298023224, 1.0, 0.69999998807907104)->normalize();
    RevisionEngine::platform::glLight(16385, 4611, setColorBuffer(vec3d->xCoord, vec3d->yCoord, vec3d->zCoord, 0.0));
    RevisionEngine::platform::glLight(16385, 4609, setColorBuffer(f1, f1, f1, 1.0f));
    RevisionEngine::platform::glLight(16385, 4608, setColorBuffer(0.0f, 0.0f, 0.0f, 1.0f));
    RevisionEngine::platform::glLight(16385, 4610, setColorBuffer(f2, f2, f2, 1.0f));
    glShadeModel(7424);
    RevisionEngine::platform::glLightModel(2899, setColorBuffer(f, f, f, 1.0f));
}

RevisionEngine::platform::GLFloatBuffer RenderHelper::setColorBuffer(double d, double d1, double d2, double d3)
{
    return setColorBuffer(static_cast<float>(d), static_cast<float>(d1), static_cast<float>(d2), static_cast<float>(d3));
}

RevisionEngine::platform::GLFloatBuffer RenderHelper::setColorBuffer(float f, float f1, float f2, float f3)
{
    colorBuffer.clear();
    colorBuffer.put(f);
    colorBuffer.put(f1);
    colorBuffer.put(f2);
    colorBuffer.put(f3);
    colorBuffer.flip();
    return colorBuffer;
}

float RenderHelper::guiItemFaceShade(float normalY)
{
    if (normalY > 0.5f)
    {
        return 1.0f;
    }
    if (normalY < -0.5f)
    {
        return 0.4f;
    }
    return 0.43f;
}

void RenderHelper::beginHudAlphaBlend(float alpha)
{
    hudAlphaBlendActive = true;
    hudAlphaValue = alpha;
    restoreHudAlphaBlend();
}

void RenderHelper::endHudAlphaBlend()
{
    hudAlphaBlendActive = false;
    glBlendFunc(770, 771);
    glEnable(3042);
}

void RenderHelper::restoreHudAlphaBlend()
{
    if (!hudAlphaBlendActive)
    {
        // Same state the entity pass would have left behind before the fade existed: blending off.
        glDisable(3042);
        return;
    }
    // GL_CONSTANT_ALPHA / GL_ONE_MINUS_CONSTANT_ALPHA (0x8003/0x8004). Using
    // the blend factor rather than the per-vertex alpha keeps layers that set
    // their own glColor alpha (armor dyes, item tints) inside the fade.
    glEnable(3042);
    glBlendColor(0.0f, 0.0f, 0.0f, hudAlphaValue);
    glBlendFunc(32771, 32772);
}

void RenderHelper::func_41089_c()
{
    glPushMatrix();
    glRotatef(-30.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(165.0f, 1.0f, 0.0f, 0.0f);
    enableStandardItemLighting();
    glPopMatrix();
}

} // namespace RevisionEngine
