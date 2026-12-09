#include "client/particle/EntityDiggingFX.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/IBlockAccess.h"
#include "client/renderer/Tessellator.h"
#include "util/EnvironmentMode.h"
#include "world/level/World.h"

namespace RevisionEngine
{

EntityDiggingFX::EntityDiggingFX(World* world, double d, double d1, double d2, double d3, double d4, double d5, Block* block, int, int j) : EntityFX(world, d, d1, d2, d3, d4, d5)
{
    blockInstance = block;
    // Pocketalways sampled the north face, both for block
    // breaking and for the hit crack particle.
    const int face = util::EnvironmentMode::isPocket() ? 2 : 0;
    setParticleTextureIndex(block->getBlockTextureFromSideAndMetadata(face, j));
    particleGravity = block->blockParticleGravity;
    particleRed = particleGreen = particleBlue = 0.6f;
    particleScale /= 2.0f;
}

EntityDiggingFX* EntityDiggingFX::func_4041_a(int i, int j, int k)
{
    if (blockInstance == Block::grass)
    {
        return this;
    }
    int l = blockInstance->colorMultiplier(worldObj, i, j, k);
    particleRed *= static_cast<float>((l >> 16) & 0xff) / 255.0f;
    particleGreen *= static_cast<float>((l >> 8) & 0xff) / 255.0f;
    particleBlue *= static_cast<float>(l & 0xff) / 255.0f;
    return this;
}

int EntityDiggingFX::getFXLayer()
{
    return 1;
}

void EntityDiggingFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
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
