#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Lava pop particle that arcs and cools.
class EntityLavaFX : public EntityFX
{
public:
    EntityLavaFX(World* world, double d, double d1, double d2);
    int getEntityBrightnessForRender(float f) override;
    float getEntityBrightness(float f) override;
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;

private:
    float lavaParticleScale;
};

} // namespace RevisionEngine
