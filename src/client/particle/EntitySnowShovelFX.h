#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Snow shovel particle that scatters and fades.
class EntitySnowShovelFX : public EntityFX
{
public:
    EntitySnowShovelFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    EntitySnowShovelFX(World* world, double d, double d1, double d2, double d3, double d4, double d5, float f);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;

private:
    float snowDigParticleScale;
};

} // namespace RevisionEngine
