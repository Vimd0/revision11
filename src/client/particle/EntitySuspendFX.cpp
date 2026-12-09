#include "client/particle/EntitySuspendFX.h"

#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntitySuspendFX::EntitySuspendFX(World* world, double d, double d1, double d2, double d3, double d4, double d5) : EntityFX(world, d, d1 - 0.125, d2, d3, d4, d5)
{
    particleRed = 0.4f;
    particleGreen = 0.4f;
    particleBlue = 0.7f;
    setParticleTextureIndex(0);
    setSize(0.01f, 0.01f);
    particleScale = particleScale * (rand->nextFloat() * 0.6f + 0.2f);
    motionX = d3 * 0.0;
    motionY = d4 * 0.0;
    motionZ = d5 * 0.0;
    particleMaxAge = static_cast<int>(16.0 / (rand->nextDouble() * 0.8 + 0.2));
}

void EntitySuspendFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    moveEntity(motionX, motionY, motionZ);
    if (worldObj->getBlockMaterial(MathHelper::floor_double(posX), MathHelper::floor_double(posY), MathHelper::floor_double(posZ)) != Material::water)
    {
        setEntityDead();
    }
    if (particleMaxAge-- <= 0)
    {
        setEntityDead();
    }
}

} // namespace RevisionEngine
