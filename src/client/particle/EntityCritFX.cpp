#include "client/particle/EntityCritFX.h"

#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/EnvironmentMode.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityCritFX::EntityCritFX(World* world, double d, double d1, double d2, double d3, double d4, double d5) : EntityCritFX(world, d, d1, d2, d3, d4, d5, 1.0f)
{
}

EntityCritFX::EntityCritFX(World* world, double d, double d1, double d2, double d3, double d4, double d5, float f) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    field_35136_ay = true;
    motionX *= 0.10000000149011612;
    motionY *= 0.10000000149011612;
    motionZ *= 0.10000000149011612;
    motionX += d3 * 0.40000000000000002;
    motionY += d4 * 0.40000000000000002;
    motionZ += d5 * 0.40000000000000002;
    particleRed = particleGreen = particleBlue = static_cast<float>(rand->nextDouble() * 0.30000001192092896 + 0.60000002384185791);
    particleScale *= 0.75f;
    particleScale *= f;
    field_35137_a = particleScale;
    if (util::EnvironmentMode::isPocket())
    {
        // Pocket keeps the scale inside the lifetime division instead of
        // truncating the base lifetime and then scaling that integer.
        particleMaxAge = static_cast<int>(6.0 / (rand->nextDouble() * 0.8 + 0.59999999999999998) * static_cast<double>(f));
    }
    else
    {
        particleMaxAge = static_cast<int>(6.0 / (rand->nextDouble() * 0.8 + 0.59999999999999998));
        particleMaxAge *= static_cast<int>(f);
    }
    noClip = false;
    setParticleTextureIndex(65);
    onUpdate();
}

void EntityCritFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    if (!field_35136_ay)
    {
        return;
    }
    float f6 = ((static_cast<float>(particleAge) + f) / static_cast<float>(particleMaxAge)) * 32.0f;
    if (f6 < 0.0f)
    {
        f6 = 0.0f;
    }
    if (f6 > 1.0f)
    {
        f6 = 1.0f;
    }
    particleScale = field_35137_a * f6;
    EntityFX::renderParticle(tessellator, f, f1, f2, f3, f4, f5);
}

void EntityCritFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    if (particleAge++ >= particleMaxAge)
    {
        setEntityDead();
    }
    moveEntity(motionX, motionY, motionZ);
    particleGreen *= 0.96f;
    particleBlue *= 0.9f;
    motionX *= 0.69999998807907104;
    motionY *= 0.69999998807907104;
    motionZ *= 0.69999998807907104;
    motionY -= 0.019999999552965164;
    if (onGround)
    {
        motionX *= 0.69999998807907104;
        motionZ *= 0.69999998807907104;
    }
}

} // namespace RevisionEngine
