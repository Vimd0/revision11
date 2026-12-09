#include "client/particle/EntityPortalFX.h"

#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityPortalFX::EntityPortalFX(World* world, double d, double d1, double d2, double d3, double d4, double d5) : EntityFX(world, d, d1, d2, d3, d4, d5)
{
    motionX = d3;
    motionY = d4;
    motionZ = d5;
    portalPosX = posX = d;
    portalPosY = posY = d1;
    portalPosZ = posZ = d2;
    float f = rand->nextFloat() * 0.6f + 0.4f;
    portalParticleScale = particleScale = rand->nextFloat() * 0.2f + 0.5f;
    particleRed = particleGreen = particleBlue = 1.0f * f;
    particleGreen *= 0.3f;
    particleRed *= 0.9f;
    particleMaxAge = static_cast<int>(rand->nextDouble() * 10.0) + 40;
    noClip = true;
    setParticleTextureIndex(static_cast<int>(rand->nextDouble() * 8.0));
}

void EntityPortalFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    float f6 = (static_cast<float>(particleAge) + f) / static_cast<float>(particleMaxAge);
    f6 = 1.0f - f6;
    f6 *= f6;
    f6 = 1.0f - f6;
    particleScale = portalParticleScale * f6;
    EntityFX::renderParticle(tessellator, f, f1, f2, f3, f4, f5);
}

int EntityPortalFX::getEntityBrightnessForRender(float f)
{
    int i = Entity::getEntityBrightnessForRender(f);
    float f1 = static_cast<float>(particleAge) / static_cast<float>(particleMaxAge);
    f1 *= f1;
    f1 *= f1;
    int j = i & 0xff;
    int k = (i >> 16) & 0xff;
    k += static_cast<int>(f1 * 15.0f * 16.0f);
    if (k > 240)
    {
        k = 240;
    }
    return j | (k << 16);
}

float EntityPortalFX::getEntityBrightness(float f)
{
    float f1 = Entity::getEntityBrightness(f);
    float f2 = static_cast<float>(particleAge) / static_cast<float>(particleMaxAge);
    f2 *= f2;
    f2 *= f2;
    return f1 * (1.0f - f2) + f2;
}

void EntityPortalFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    float f = static_cast<float>(particleAge) / static_cast<float>(particleMaxAge);
    float f1 = f;
    f = -f + f * f * 2.0f;
    f = 1.0f - f;
    posX = portalPosX + motionX * static_cast<double>(f);
    posY = portalPosY + motionY * static_cast<double>(f) + static_cast<double>(1.0f - f1);
    posZ = portalPosZ + motionZ * static_cast<double>(f);
    if (particleAge++ >= particleMaxAge)
    {
        setEntityDead();
    }
}

} // namespace RevisionEngine
