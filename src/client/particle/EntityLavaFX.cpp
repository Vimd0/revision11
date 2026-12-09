#include "client/particle/EntityLavaFX.h"

#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/EnvironmentMode.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityLavaFX::EntityLavaFX(World* world, double d, double d1, double d2) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    motionX *= 0.80000001192092896;
    motionY *= 0.80000001192092896;
    motionZ *= 0.80000001192092896;
    motionY = rand->nextFloat() * 0.4f + 0.05f;
    particleRed = particleGreen = particleBlue = 1.0f;
    particleScale *= rand->nextFloat() * 2.0f + 0.2f;
    lavaParticleScale = particleScale;
    particleMaxAge = static_cast<int>(16.0 / (rand->nextDouble() * 0.8 + 0.2));
    noClip = false;
    setParticleTextureIndex(49);
}

int EntityLavaFX::getEntityBrightnessForRender(float f)
{
    if (util::EnvironmentMode::isPocket())
    {
        // Pocket is full brightness.
        return 0xf000f0;
    }
    float f1 = (static_cast<float>(particleAge) + f) / static_cast<float>(particleMaxAge);
    if (f1 < 0.0f)
    {
        f1 = 0.0f;
    }
    if (f1 > 1.0f)
    {
        f1 = 1.0f;
    }
    int i = Entity::getEntityBrightnessForRender(f);
    int j = i >> 16 & 0xff;
    return 0xf0 | (j << 16);
}

float EntityLavaFX::getEntityBrightness(float f)
{
    (void)f;
    return 1.0f;
}

void EntityLavaFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    float f6 = (static_cast<float>(particleAge) + f) / static_cast<float>(particleMaxAge);
    particleScale = lavaParticleScale * (1.0f - f6 * f6);
    EntityFX::renderParticle(tessellator, f, f1, f2, f3, f4, f5);
}

void EntityLavaFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    if (particleAge++ >= particleMaxAge)
    {
        setEntityDead();
    }
    float f = static_cast<float>(particleAge) / static_cast<float>(particleMaxAge);
    if (rand->nextFloat() > f)
    {
        worldObj->spawnParticle("smoke", posX, posY, posZ, motionX, motionY, motionZ);
    }
    motionY -= 0.029999999999999999;
    moveEntity(motionX, motionY, motionZ);
    motionX *= 0.99900001287460327;
    motionY *= 0.99900001287460327;
    motionZ *= 0.99900001287460327;
    if (onGround)
    {
        motionX *= 0.69999998807907104;
        motionZ *= 0.69999998807907104;
    }
}

} // namespace RevisionEngine
