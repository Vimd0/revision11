#include "client/particle/EntityRainFX.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFluid.h"
#include "world/level/material/Material.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityRainFX::EntityRainFX(World* world, double d, double d1, double d2) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    motionX *= 0.30000001192092896;
    motionY = rand->nextDouble() * 0.2 + 0.1;
    motionZ *= 0.30000001192092896;
    particleRed = 1.0f;
    particleGreen = 1.0f;
    particleBlue = 1.0f;
    setParticleTextureIndex(19 + rand->nextInt(4));
    setSize(0.01f, 0.01f);
    particleGravity = 0.06f;
    particleMaxAge = static_cast<int>(8.0 / (rand->nextDouble() * 0.8 + 0.2));
}

void EntityRainFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    EntityFX::renderParticle(tessellator, f, f1, f2, f3, f4, f5);
}

void EntityRainFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    motionY -= particleGravity;
    moveEntity(motionX, motionY, motionZ);
    motionX *= 0.98000001907348633;
    motionY *= 0.98000001907348633;
    motionZ *= 0.98000001907348633;
    if (particleMaxAge-- <= 0)
    {
        setEntityDead();
    }
    if (onGround)
    {
        if (rand->nextDouble() < 0.5)
        {
            setEntityDead();
        }
        motionX *= 0.69999998807907104;
        motionZ *= 0.69999998807907104;
    }
    Material* material = worldObj->getBlockMaterial(MathHelper::floor_double(posX), MathHelper::floor_double(posY), MathHelper::floor_double(posZ));
    if (material->getIsLiquid() || material->isSolid())
    {
        double d = static_cast<float>(MathHelper::floor_double(posY) + 1) - BlockFluid::getFluidHeightPercent(worldObj->getBlockMetadata(MathHelper::floor_double(posX), MathHelper::floor_double(posY), MathHelper::floor_double(posZ)));
        if (posY < d)
        {
            setEntityDead();
        }
    }
}

} // namespace RevisionEngine
