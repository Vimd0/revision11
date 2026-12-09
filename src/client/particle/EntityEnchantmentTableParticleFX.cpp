#include "client/particle/EntityEnchantmentTableParticleFX.h"

#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityEnchantmentTableParticleFX::EntityEnchantmentTableParticleFX(World* world, double d, double d1, double d2, double d3, double d4, double d5) : EntityFX(world, d, d1, d2, d3, d4, d5)
{
    motionX = d3;
    motionY = d4;
    motionZ = d5;
    field_40109_aw = posX = d;
    field_40108_ax = posY = d1;
    field_40106_ay = posZ = d2;
    float f = rand->nextFloat() * 0.6f + 0.4f;
    field_40107_a = particleScale = rand->nextFloat() * 0.5f + 0.2f;
    particleRed = particleGreen = particleBlue = 1.0f * f;
    particleGreen *= 0.9f;
    particleRed *= 0.9f;
    particleMaxAge = static_cast<int>(rand->nextDouble() * 10.0) + 30;
    noClip = true;
    setParticleTextureIndex(static_cast<int>(rand->nextDouble() * 26.0 + 1.0 + 224.0));
}

void EntityEnchantmentTableParticleFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    EntityFX::renderParticle(tessellator, f, f1, f2, f3, f4, f5);
}

int EntityEnchantmentTableParticleFX::getEntityBrightnessForRender(float f)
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

float EntityEnchantmentTableParticleFX::getEntityBrightness(float f)
{
    float f1 = Entity::getEntityBrightness(f);
    float f2 = static_cast<float>(particleAge) / static_cast<float>(particleMaxAge);
    f2 *= f2;
    f2 *= f2;
    return f1 * (1.0f - f2) + f2;
}

void EntityEnchantmentTableParticleFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    float f = static_cast<float>(particleAge) / static_cast<float>(particleMaxAge);
    f = 1.0f - f;
    float f1 = 1.0f - f;
    f1 *= f1;
    f1 *= f1;
    posX = field_40109_aw + motionX * static_cast<double>(f);
    posY = (field_40108_ax + motionY * static_cast<double>(f)) - static_cast<double>(f1 * 1.2f);
    posZ = field_40106_ay + motionZ * static_cast<double>(f);
    if (particleAge++ >= particleMaxAge)
    {
        setEntityDead();
    }
}

} // namespace RevisionEngine
