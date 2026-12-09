#include "client/particle/EntitySpellParticleFX.h"

#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntitySpellParticleFX::EntitySpellParticleFX(World* world, double d, double d1, double d2, double d3, double d4, double d5) : EntityFX(world, d, d1, d2, d3, d4, d5)
{
    field_40111_a = 128;
    motionY *= 0.20000000298023224;
    if (d3 == 0.0 && d5 == 0.0)
    {
        motionX *= 0.10000000149011612;
        motionZ *= 0.10000000149011612;
    }
    particleScale *= 0.75f;
    particleMaxAge = static_cast<int>(8.0 / (rand->nextDouble() * 0.8 + 0.2));
    noClip = false;
}

void EntitySpellParticleFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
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
    EntityFX::renderParticle(tessellator, f, f1, f2, f3, f4, f5);
}

void EntitySpellParticleFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    if (particleAge++ >= particleMaxAge)
    {
        setEntityDead();
    }
    setParticleTextureIndex(field_40111_a + (7 - (particleAge * 8) / particleMaxAge));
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

void EntitySpellParticleFX::func_40110_b(int i)
{
    field_40111_a = i;
}

} // namespace RevisionEngine
