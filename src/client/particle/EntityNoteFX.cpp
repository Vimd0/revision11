#include "client/particle/EntityNoteFX.h"

#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityNoteFX::EntityNoteFX(World* world, double d, double d1, double d2, double d3, double d4, double d5) : EntityNoteFX(world, d, d1, d2, d3, d4, d5, 2.0f)
{
}

EntityNoteFX::EntityNoteFX(World* world, double d, double d1, double d2, double d3, double, double, float f) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    motionX *= 0.0099999997764825821;
    motionY *= 0.0099999997764825821;
    motionZ *= 0.0099999997764825821;
    motionY += 0.20000000000000001;
    particleRed = MathHelper::sin((static_cast<float>(d3) + 0.0f) * 3.141593f * 2.0f) * 0.65f + 0.35f;
    particleGreen = MathHelper::sin((static_cast<float>(d3) + 0.3333333f) * 3.141593f * 2.0f) * 0.65f + 0.35f;
    particleBlue = MathHelper::sin((static_cast<float>(d3) + 0.6666667f) * 3.141593f * 2.0f) * 0.65f + 0.35f;
    particleScale *= 0.75f;
    particleScale *= f;
    noteParticleScale = particleScale;
    particleMaxAge = 6;
    noClip = false;
    setParticleTextureIndex(64);
}

void EntityNoteFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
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
    particleScale = noteParticleScale * f6;
    EntityFX::renderParticle(tessellator, f, f1, f2, f3, f4, f5);
}

void EntityNoteFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    if (particleAge++ >= particleMaxAge)
    {
        setEntityDead();
    }
    moveEntity(motionX, motionY, motionZ);
    if (posY == prevPosY)
    {
        motionX *= 1.1000000000000001;
        motionZ *= 1.1000000000000001;
    }
    motionX *= 0.6600000262260437;
    motionY *= 0.6600000262260437;
    motionZ *= 0.6600000262260437;
    if (onGround)
    {
        motionX *= 0.69999998807907104;
        motionZ *= 0.69999998807907104;
    }
}

} // namespace RevisionEngine
