#include "client/particle/EntityBreakingFX.h"

#include "world/level/block/Block.h"
#include "world/item/Item.h"
#include "client/renderer/Tessellator.h"
#include "world/level/World.h"

namespace RevisionEngine
{

EntityBreakingFX::EntityBreakingFX(World* world, double d, double d1, double d2, Item* item) : EntityFX(world, d, d1, d2, 0.0, 0.0, 0.0)
{
    setParticleTextureIndex(item->getIconFromDamage(0));
    particleRed = particleGreen = particleBlue = 1.0f;
    particleGravity = Block::blockSnow->blockParticleGravity;
    particleScale /= 2.0f;
}

EntityBreakingFX::EntityBreakingFX(World* world, double d, double d1, double d2, double d3, double d4, double d5, Item* item) : EntityBreakingFX(world, d, d1, d2, item)
{
    motionX *= 0.10000000149011612;
    motionY *= 0.10000000149011612;
    motionZ *= 0.10000000149011612;
    motionX += d3;
    motionY += d4;
    motionZ += d5;
}

int EntityBreakingFX::getFXLayer()
{
    return 2;
}

void EntityBreakingFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    float f6 = (static_cast<float>(getParticleTextureIndex() % 16) + particleTextureJitterX / 4.0f) / 16.0f;
    float f7 = f6 + 0.01560938f;
    float f8 = (static_cast<float>(getParticleTextureIndex() / 16) + particleTextureJitterY / 4.0f) / 16.0f;
    float f9 = f8 + 0.01560938f;
    float f10 = 0.1f * particleScale;
    float f11 = static_cast<float>((prevPosX + (posX - prevPosX) * static_cast<double>(f)) - interpPosX);
    float f12 = static_cast<float>((prevPosY + (posY - prevPosY) * static_cast<double>(f)) - interpPosY);
    float f13 = static_cast<float>((prevPosZ + (posZ - prevPosZ) * static_cast<double>(f)) - interpPosZ);
    float f14 = 1.0f;
    tessellator->setColorOpaque_F(f14 * particleRed, f14 * particleGreen, f14 * particleBlue);
    tessellator->addVertexWithUV(f11 - f1 * f10 - f4 * f10, f12 - f2 * f10, f13 - f3 * f10 - f5 * f10, f6, f9);
    tessellator->addVertexWithUV((f11 - f1 * f10) + f4 * f10, f12 + f2 * f10, (f13 - f3 * f10) + f5 * f10, f6, f8);
    tessellator->addVertexWithUV(f11 + f1 * f10 + f4 * f10, f12 + f2 * f10, f13 + f3 * f10 + f5 * f10, f7, f8);
    tessellator->addVertexWithUV((f11 + f1 * f10) - f4 * f10, f12 - f2 * f10, (f13 + f3 * f10) - f5 * f10, f7, f9);
}

} // namespace RevisionEngine
