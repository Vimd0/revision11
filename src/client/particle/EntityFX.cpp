#include "client/particle/EntityFX.h"

#include "client/renderer/Tessellator.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cmath>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

double EntityFX::interpPosX = 0.0;
double EntityFX::interpPosY = 0.0;
double EntityFX::interpPosZ = 0.0;

EntityFX::EntityFX(World* world, double d, double d1, double d2, double d3, double d4, double d5) : Entity(world)
{
    particleAge = 0;
    particleMaxAge = 0;
    setSize(0.2f, 0.2f);
    yOffset = height / 2.0f;
    setPosition(d, d1, d2);
    particleRed = particleGreen = particleBlue = 1.0f;
    motionX = d3 + static_cast<double>(static_cast<float>(rand->nextDouble() * 2.0 - 1.0) * 0.4f);
    motionY = d4 + static_cast<double>(static_cast<float>(rand->nextDouble() * 2.0 - 1.0) * 0.4f);
    motionZ = d5 + static_cast<double>(static_cast<float>(rand->nextDouble() * 2.0 - 1.0) * 0.4f);
    float f = static_cast<float>(rand->nextDouble() + rand->nextDouble() + 1.0) * 0.15f;
    float f1 = MathHelper::sqrt_double(motionX * motionX + motionY * motionY + motionZ * motionZ);
    motionX = (motionX / static_cast<double>(f1)) * static_cast<double>(f * 0.40000000596046448f);
    motionY = (motionY / static_cast<double>(f1)) * static_cast<double>(f * 0.40000000596046448f) + 0.10000000149011612;
    motionZ = (motionZ / static_cast<double>(f1)) * static_cast<double>(f * 0.40000000596046448f);
    particleTextureJitterX = rand->nextFloat() * 3.0f;
    particleTextureJitterY = rand->nextFloat() * 3.0f;
    particleScale = (rand->nextFloat() * 0.5f + 0.5f) * 2.0f;
    particleMaxAge = static_cast<int>(4.0f / (rand->nextFloat() * 0.9f + 0.1f));
    particleAge = 0;
}

EntityFX* EntityFX::multiplyVelocity(float f)
{
    motionX *= f;
    motionY = (motionY - 0.10000000149011612) * static_cast<double>(f) + 0.10000000149011612;
    motionZ *= f;
    return this;
}

EntityFX* EntityFX::func_405_d(float f)
{
    setSize(0.2f * f, 0.2f * f);
    particleScale *= f;
    return this;
}

void EntityFX::func_40097_b(float f, float f1, float f2)
{
    particleRed = f;
    particleGreen = f1;
    particleBlue = f2;
}

float EntityFX::func_40098_n() const { return particleRed; }
float EntityFX::func_40101_o() const { return particleGreen; }
float EntityFX::func_40102_p() const { return particleBlue; }

bool EntityFX::canTriggerWalking()
{
    return false;
}

void EntityFX::entityInit()
{
}

void EntityFX::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    if (particleAge++ >= particleMaxAge)
    {
        setEntityDead();
    }
    motionY -= 0.040000000000000001 * static_cast<double>(particleGravity);
    moveEntity(motionX, motionY, motionZ);
    motionX *= 0.98000001907348633;
    motionY *= 0.98000001907348633;
    motionZ *= 0.98000001907348633;
    if (onGround)
    {
        motionX *= 0.69999998807907104;
        motionZ *= 0.69999998807907104;
    }
}

void EntityFX::renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5)
{
    float f6 = static_cast<float>(particleTextureIndex % 16) / 16.0f;
    float f7 = f6 + 0.0624375f;
    float f8 = static_cast<float>(particleTextureIndex / 16) / 16.0f;
    float f9 = f8 + 0.0624375f;
    float f10 = 0.1f * particleScale;
    float f11 = static_cast<float>((prevPosX + (posX - prevPosX) * static_cast<double>(f)) - interpPosX);
    float f12 = static_cast<float>((prevPosY + (posY - prevPosY) * static_cast<double>(f)) - interpPosY);
    float f13 = static_cast<float>((prevPosZ + (posZ - prevPosZ) * static_cast<double>(f)) - interpPosZ);
    float f14 = 1.0f;
    tessellator->setColorOpaque_F(particleRed * f14, particleGreen * f14, particleBlue * f14);
    tessellator->addVertexWithUV(f11 - f1 * f10 - f4 * f10, f12 - f2 * f10, f13 - f3 * f10 - f5 * f10, f7, f9);
    tessellator->addVertexWithUV((f11 - f1 * f10) + f4 * f10, f12 + f2 * f10, (f13 - f3 * f10) + f5 * f10, f7, f8);
    tessellator->addVertexWithUV(f11 + f1 * f10 + f4 * f10, f12 + f2 * f10, f13 + f3 * f10 + f5 * f10, f6, f8);
    tessellator->addVertexWithUV((f11 + f1 * f10) - f4 * f10, f12 - f2 * f10, (f13 + f3 * f10) - f5 * f10, f6, f9);
}

int EntityFX::getFXLayer()
{
    return 0;
}

void EntityFX::setParticleTextureIndex(int i)
{
    particleTextureIndex = i;
}
int EntityFX::getParticleTextureIndex() const { return particleTextureIndex; }

} // namespace RevisionEngine
