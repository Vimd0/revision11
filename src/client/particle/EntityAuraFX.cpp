#include "client/particle/EntityAuraFX.h"

#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityAuraFX::EntityAuraFX(World* world, double d, double d1, double d2, double d3, double d4, double d5) : EntityFX(world, d, d1, d2, d3, d4, d5)
{
    float f = rand->nextFloat() * 0.1f + 0.2f;
    particleRed = f;
    particleGreen = f;
    particleBlue = f;
    setParticleTextureIndex(0);
    setSize(0.02f, 0.02f);
    particleScale = particleScale * (rand->nextFloat() * 0.6f + 0.5f);
    motionX *= 0.019999999552965164;
    motionY *= 0.019999999552965164;
    motionZ *= 0.019999999552965164;
    particleMaxAge = static_cast<int>(20.0 / (rand->nextDouble() * 0.8 + 0.2));
    noClip = true;
}

void EntityAuraFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    moveEntity(motionX, motionY, motionZ);
    motionX *= 0.98999999999999999;
    motionY *= 0.98999999999999999;
    motionZ *= 0.98999999999999999;
    if (particleMaxAge-- <= 0)
    {
        setEntityDead();
    }
}

} // namespace RevisionEngine
