#include "client/particle/EntityLargeExplodeFX.h"

#include "client/renderer/RenderEngine.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/EnvironmentMode.h"
#include "util/Random.h"

#include "platform/GL.h"

namespace RevisionEngine
{

EntityLargeExplodeFX::EntityLargeExplodeFX(RenderEngine* renderengine, World* world, double d, double d1, double d2, double d3, double, double) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    field_35130_a = 0;
    field_35129_ay = 0;
    field_35128_az = renderengine;
    field_35129_ay = 6 + rand->nextInt(4);
    particleRed = particleGreen = particleBlue = rand->nextFloat() * 0.6f + 0.4f;
    field_35131_aA = 1.0f - static_cast<float>(d3) * 0.5f;
}

void EntityLargeExplodeFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    // Beta has no misc/explosion burst.
    if (util::EnvironmentMode::isBeta())
    {
        return;
    }
    int i = static_cast<int>((((static_cast<float>(field_35130_a) + f) * 15.0f) / static_cast<float>(field_35129_ay)));
    if (i > 15)
    {
        return;
    }
    field_35128_az->bindTexture(field_35128_az->getTexture("/misc/explosion.png"));
    float f6 = static_cast<float>(i % 4) / 4.0f;
    float f7 = f6 + 0.24975f;
    float f8 = static_cast<float>(i / 4) / 4.0f;
    float f9 = f8 + 0.24975f;
    float f10 = 2.0f * field_35131_aA;
    float f11 = static_cast<float>((prevPosX + (posX - prevPosX) * static_cast<double>(f)) - interpPosX);
    float f12 = static_cast<float>((prevPosY + (posY - prevPosY) * static_cast<double>(f)) - interpPosY);
    float f13 = static_cast<float>((prevPosZ + (posZ - prevPosZ) * static_cast<double>(f)) - interpPosZ);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(2896);
    RenderHelper::disableStandardItemLighting();
    tessellator->startDrawingQuads();
    tessellator->setColorRGBA_F(particleRed, particleGreen, particleBlue, 1.0f);
    tessellator->setNormal(0.0f, 1.0f, 0.0f);
    tessellator->setBrightness(240);
    tessellator->addVertexWithUV(f11 - f1 * f10 - f4 * f10, f12 - f2 * f10, f13 - f3 * f10 - f5 * f10, f7, f9);
    tessellator->addVertexWithUV((f11 - f1 * f10) + f4 * f10, f12 + f2 * f10, (f13 - f3 * f10) + f5 * f10, f7, f8);
    tessellator->addVertexWithUV(f11 + f1 * f10 + f4 * f10, f12 + f2 * f10, f13 + f3 * f10 + f5 * f10, f6, f8);
    tessellator->addVertexWithUV((f11 + f1 * f10) - f4 * f10, f12 - f2 * f10, (f13 + f3 * f10) - f5 * f10, f6, f9);
    tessellator->draw();
    glPolygonOffset(0.0f, 0.0f);
    glEnable(2896);
}

int EntityLargeExplodeFX::getEntityBrightnessForRender(float f)
{
    (void)f;
    return 61680;
}

void EntityLargeExplodeFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    field_35130_a++;
    if (field_35130_a == field_35129_ay)
    {
        setEntityDead();
    }
}

int EntityLargeExplodeFX::getFXLayer()
{
    return 3;
}

} // namespace RevisionEngine
