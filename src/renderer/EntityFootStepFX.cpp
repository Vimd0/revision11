#include "renderer/EntityFootStepFX.h"

#include "renderer/RenderEngine.h"
#include "renderer/Tessellator.h"
#include "world/World.h"
#include "util/MathHelper.h"

#include "platform/GL.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityFootStepFX::EntityFootStepFX(RenderEngine* renderengine, World* world, double d, double d1, double d2) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    field_27018_a = 0;
    field_27020_o = 0;
    currentFootSteps = renderengine;
    motionX = motionY = motionZ = 0.0;
    field_27020_o = 200;
}

void EntityFootStepFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    float f6 = (static_cast<float>(field_27018_a) + f) / static_cast<float>(field_27020_o);
    f6 *= f6;
    float f7 = 2.0f - f6 * 2.0f;
    if (f7 > 1.0f)
    {
        f7 = 1.0f;
    }
    f7 *= 0.2f;
    glDisable(2896);
    float f8 = 0.125f;
    float f9 = static_cast<float>(posX - interpPosX);
    float f10 = static_cast<float>(posY - interpPosY);
    float f11 = static_cast<float>(posZ - interpPosZ);
    float f12 = worldObj->getLightBrightness(MathHelper::floor_double(posX), MathHelper::floor_double(posY), MathHelper::floor_double(posZ));
    currentFootSteps->bindTexture(currentFootSteps->getTexture("/misc/footprint.png"));
    glEnable(3042);
    glBlendFunc(770, 771);
    tessellator->startDrawingQuads();
    tessellator->setColorRGBA_F(f12, f12, f12, f7);
    tessellator->addVertexWithUV(f9 - f8, f10, f11 + f8, 0.0, 1.0);
    tessellator->addVertexWithUV(f9 + f8, f10, f11 + f8, 1.0, 1.0);
    tessellator->addVertexWithUV(f9 + f8, f10, f11 - f8, 1.0, 0.0);
    tessellator->addVertexWithUV(f9 - f8, f10, f11 - f8, 0.0, 0.0);
    tessellator->draw();
    glDisable(3042);
    glEnable(2896);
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
