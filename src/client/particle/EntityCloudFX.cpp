#include "client/particle/EntityCloudFX.h"

#include "world/entity/player/EntityPlayer.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityCloudFX::EntityCloudFX(World* world, double d, double d1, double d2, double d3, double d4, double d5) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    float f = 2.5f;
    motionX *= 0.10000000149011612;
    motionY *= 0.10000000149011612;
    motionZ *= 0.10000000149011612;
    motionX += d3;
    motionY += d4;
    motionZ += d5;
    particleRed = particleGreen = particleBlue = 1.0f - static_cast<float>(rand->nextDouble() * 0.30000001192092896);
    particleScale *= 0.75f;
    particleScale *= f;
    field_35135_a = particleScale;
    particleMaxAge = static_cast<int>(8.0 / (rand->nextDouble() * 0.8 + 0.29999999999999999));
    particleMaxAge *= static_cast<int>(f);
    noClip = false;
}

void EntityCloudFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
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
    particleScale = field_35135_a * f6;
    EntityFX::renderParticle(tessellator, f, f1, f2, f3, f4, f5);
}

void EntityCloudFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    if (particleAge++ >= particleMaxAge)
    {
        setEntityDead();
    }
    setParticleTextureIndex(7 - (particleAge * 8) / particleMaxAge);
    moveEntity(motionX, motionY, motionZ);
    motionX *= 0.95999997854232788;
    motionY *= 0.95999997854232788;
    motionZ *= 0.95999997854232788;
    EntityPlayer* entityplayer = worldObj->getClosestPlayerToEntity(this, 2.0);
    if (entityplayer != nullptr && posY > entityplayer->boundingBox->minY)
    {
        posY += (entityplayer->boundingBox->minY - posY) * 0.20000000000000001;
        motionY += (entityplayer->motionY - motionY) * 0.20000000000000001;
        setPosition(posX, posY, posZ);
    }
    if (onGround)
    {
        motionX *= 0.69999998807907104;
        motionZ *= 0.69999998807907104;
    }
}

} // namespace RevisionEngine
