#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Smoke particle that rises, expands and fades.
class EntitySmokeFX : public EntityFX
{
public:
    EntitySmokeFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    EntitySmokeFX(World* world, double d, double d1, double d2, double d3, double d4, double d5, float f);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;

private:
    float smokeParticleScale;
};

} // namespace RevisionEngine
