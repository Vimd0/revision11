#include "client/particle/EntitySmokeFX.h"

#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/EnvironmentMode.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntitySmokeFX::EntitySmokeFX(World* world, double d, double d1, double d2, double d3, double d4, double d5) : EntitySmokeFX(world, d, d1, d2, d3, d4, d5, 1.0f)
{
}

EntitySmokeFX::EntitySmokeFX(World* world, double d, double d1, double d2, double d3, double d4, double d5, float f) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    motionX *= 0.10000000149011612;
    motionY *= 0.10000000149011612;
    motionZ *= 0.10000000149011612;
    motionX += d3;
    motionY += d4;
    motionZ += d5;
    particleScale *= 0.75f;
    particleScale *= f;
    smokeParticleScale = particleScale;
    if (util::EnvironmentMode::isPocket())
    {
        // Pocket's SmokeParticle is darker and scales the lifespan before
        // truncating, so large smoke lives about a quarter as long as the Java formula.
        particleRed = particleGreen = particleBlue = static_cast<float>(rand->nextDouble() * 0.5);
        particleMaxAge = static_cast<int>(f * 8.0 / (rand->nextDouble() * 0.8 + 0.2));
    }
    else
    {
        particleRed = particleGreen = particleBlue = static_cast<float>(rand->nextDouble() * 0.30000001192092896);
        particleMaxAge = static_cast<int>(8.0 / (rand->nextDouble() * 0.8 + 0.2));
        particleMaxAge *= static_cast<int>(f);
    }
    noClip = false;
}

void EntitySmokeFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    float f6 = ((static_cast<float>(particleAge) + f) / static_cast<float>(particleMaxAge)) * 32.0f;
    if (f6 < 0.0f)
    {
        f6 = 0.0f;
    }
    if (f6 > 1.0f)
    {
        f6 = 1.0f;
    }
    particleScale = smokeParticleScale * f6;
    EntityFX::renderParticle(tessellator, f, f1, f2, f3, f4, f5);
}

void EntitySmokeFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    if (particleAge++ >= particleMaxAge)
    {
        setEntityDead();
    }
    setParticleTextureIndex(7 - (particleAge * 8) / particleMaxAge);
    motionY += 0.0040000000000000001;
    moveEntity(motionX, motionY, motionZ);
    if (posY == prevPosY)
    {
        motionX *= 1.1000000000000001;
        motionZ *= 1.1000000000000001;
    }
    motionX *= 0.95999997854232788;
    motionY *= 0.95999997854232788;
    motionZ *= 0.95999997854232788;
    if (onGround)
    {
        motionX *= 0.69999998807907104;
        motionZ *= 0.69999998807907104;
    }
}

} // namespace RevisionEngine
