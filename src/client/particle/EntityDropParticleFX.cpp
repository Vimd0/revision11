#include "client/particle/EntityDropParticleFX.h"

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

EntityDropParticleFX::EntityDropParticleFX(World* world, double d, double d1, double d2, Material* material) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    motionX = motionY = motionZ = 0.0;
    if (material == Material::water)
    {
        particleRed = 0.0f;
        particleGreen = 0.0f;
        particleBlue = 1.0f;
    }
    else
    {
        particleRed = 1.0f;
        particleGreen = 0.0f;
        particleBlue = 0.0f;
    }
    setParticleTextureIndex(113);
    setSize(0.01f, 0.01f);
    particleGravity = 0.06f;
    field_40103_a = material;
    field_40104_aw = 40;
    particleMaxAge = static_cast<int>(64.0 / (rand->nextDouble() * 0.8 + 0.2));
    motionX = motionY = motionZ = 0.0;
}

void EntityDropParticleFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    EntityFX::renderParticle(tessellator, f, f1, f2, f3, f4, f5);
}

int EntityDropParticleFX::getEntityBrightnessForRender(float f)
{
    if (field_40103_a == Material::water)
    {
        return Entity::getEntityBrightnessForRender(f);
    }
    return 257;
}

float EntityDropParticleFX::getEntityBrightness(float f)
{
    if (field_40103_a == Material::water)
    {
        return Entity::getEntityBrightness(f);
    }
    return 1.0f;
}

void EntityDropParticleFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    if (field_40103_a == Material::water)
    {
        particleRed = 0.2f;
        particleGreen = 0.3f;
        particleBlue = 1.0f;
    }
    else
    {
        particleRed = 1.0f;
        particleGreen = 16.0f / static_cast<float>((40 - field_40104_aw) + 16);
        particleBlue = 4.0f / static_cast<float>((40 - field_40104_aw) + 8);
    }
    motionY -= particleGravity;
    if (field_40104_aw-- > 0)
    {
        motionX *= 0.02;
        motionY *= 0.02;
        motionZ *= 0.02;
        setParticleTextureIndex(113);
    }
    else
    {
        setParticleTextureIndex(112);
    }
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
        if (field_40103_a == Material::water)
        {
            setEntityDead();
            worldObj->spawnParticle("splash", posX, posY, posZ, 0.0, 0.0, 0.0);
        }
        else
        {
            setParticleTextureIndex(114);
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
