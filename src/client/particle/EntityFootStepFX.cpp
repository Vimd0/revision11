#include "client/particle/EntityFootStepFX.h"

#include "client/renderer/RenderEngine.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/MathHelper.h"

#include "platform/GL.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityFootStepFX::EntityFootStepFX(RenderEngine* renderengine, World* world, double d, double d1, double d2, float yaw, float alpha) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    field_27018_a = 0;
    field_27020_o = 0;
    footprintYaw = yaw;
    footprintAlpha = alpha;
    currentFootSteps = renderengine;
    motionX = motionY = motionZ = 0.0;
    field_27020_o = 200;
}

void EntityFootStepFX::renderParticle(Tessellator* tessellator, float f, float, float, float, float, float)
{
    float f6 = (static_cast<float>(field_27018_a) + f) / static_cast<float>(field_27020_o);
    f6 *= f6;
    float f7 = 2.0f - f6 * 2.0f;
    if (f7 > 1.0f)
    {
        f7 = 1.0f;
    }
    f7 *= footprintAlpha;
    const bool lightingWasEnabled = glIsEnabled(2896) != 0;
    glDisable(2896);
    float f8 = 0.125f;
    float f9 = static_cast<float>(posX - interpPosX);
    float f10 = static_cast<float>(posY - interpPosY);
    float f11 = static_cast<float>(posZ - interpPosZ);
    //float f12 = worldObj->getLightBrightness(MathHelper::floor_double(posX), MathHelper::floor_double(posY), MathHelper::floor_double(posZ));
    currentFootSteps->bindTexture(currentFootSteps->getTexture("/misc/footprint.png"));
    glEnable(3042);
    glBlendFunc(770, 771);
    tessellator->startDrawingQuads();
    tessellator->setBrightness(worldObj->getLightBrightnessForSkyBlocks(MathHelper::floor_double(posX), MathHelper::floor_double(posY), MathHelper::floor_double(posZ), 0));
    tessellator->setColorRGBA_F(1.0f, 1.0f, 1.0f, f7);
    const float f13 = footprintYaw * 0.017453292f;
    const float f14 = MathHelper::cos(f13);
    const float f15 = MathHelper::sin(f13);
    auto addCorner = [&](float f16, float f17, float f18, float f19)
    {
        const float f20 = f16 * f14 - f17 * f15;
        const float f21 = f16 * f15 + f17 * f14;
        tessellator->addVertexWithUV(f9 + f20, f10, f11 + f21, f18, f19);
    };
    addCorner(-f8, f8, 0.0f, 1.0f);
    addCorner(f8, f8, 1.0f, 1.0f);
    addCorner(f8, -f8, 1.0f, 0.0f);
    addCorner(-f8, -f8, 0.0f, 0.0f);
    tessellator->draw();
    glDisable(3042);
    if (lightingWasEnabled)
    {
        glEnable(2896);
    }
}

void EntityFootStepFX::onUpdate()
{
    field_27018_a++;
    if (field_27018_a == field_27020_o)
    {
        setEntityDead();
    }
}

int EntityFootStepFX::getFXLayer()
{
    return 3;
}

} // namespace RevisionEngine
