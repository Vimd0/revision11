#include "client/particle/EntityDragonBreathFX.h"

#include "client/renderer/Tessellator.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityDragonBreathFX::EntityDragonBreathFX(World* world, double x, double y, double z, double motionX, double motionY, double motionZ) : EntityFX(world, x, y, z, 0.0, 0.0, 0.0), hasHitGround(false)
{
    this->motionX = motionX;
    this->motionY = motionY;
    this->motionZ = motionZ;

    particleRed = 0.55f;
    particleGreen = 0.2f;
    particleBlue = 0.85f;
    particleScale *= 0.75f;
    initialScale = particleScale;
    particleMaxAge = static_cast<int>(20.0 / (rand->nextDouble() * 0.8 + 0.2));
    noClip = false;
    setParticleTextureIndex(5);
}

void EntityDragonBreathFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    float lifeScale = ((static_cast<float>(particleAge) + f) / static_cast<float>(particleMaxAge)) * 32.0f;
    if (lifeScale < 0.0f)
    {
        lifeScale = 0.0f;
    }
    if (lifeScale > 1.0f)
    {
        lifeScale = 1.0f;
    }
    particleScale = initialScale * lifeScale;
    EntityFX::renderParticle(tessellator, f, f1, f2, f3, f4, f5);
}

void EntityDragonBreathFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;

    if (particleAge++ >= particleMaxAge)
    {
        setEntityDead();
    }

    int frame = 5 + (3 * particleAge) / particleMaxAge;
    if (frame > 7)
    {
        frame = 7;
    }
    setParticleTextureIndex(frame);

    if (onGround)
    {
        motionY = 0.0;
        hasHitGround = true;
    }
    if (hasHitGround)
    {
        motionY += 0.002;
    }

    moveEntity(motionX, motionY, motionZ);

    // Dragon breath expands horizontally while it is not falling.
    if (posY == prevPosY)
    {
        motionX *= 1.1;
        motionZ *= 1.1;
    }
    motionX *= 0.96;
    motionZ *= 0.96;
    if (hasHitGround)
    {
        motionY *= 0.96;
    }
}

} // namespace RevisionEngine
