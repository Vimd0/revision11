#pragma once

#include "world/entity/Entity.h"

namespace RevisionEngine
{

class Tessellator;

// Base class for world particles. It stores the texture index, age, size, colour and gravity.
class EntityFX : public Entity
{
public:
    static double interpPosX;
    static double interpPosY;
    static double interpPosZ;

    EntityFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);

    EntityFX* multiplyVelocity(float f);
    EntityFX* func_405_d(float f);
    void func_40097_b(float f, float f1, float f2);
    float func_40098_n() const;
    float func_40101_o() const;
    float func_40102_p() const;

    void onUpdate() override;
    virtual void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5);
    virtual int getFXLayer();

    void writeEntityToNBT(RevisionEngine::nbt::NBTTagCompound*) override {}
    void readEntityFromNBT(RevisionEngine::nbt::NBTTagCompound*) override {}

    void setParticleTextureIndex(int i);
    int getParticleTextureIndex() const;

protected:
    void entityInit() override;
    bool canTriggerWalking() override;

    int particleTextureIndex;
    float particleTextureJitterX;
    float particleTextureJitterY;
    int particleAge;
    int particleMaxAge;
    float particleScale;
    float particleGravity;
    float particleRed;
    float particleGreen;
    float particleBlue;
};

} // namespace RevisionEngine

