#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Heart particle that rises while it shrinks.
class EntityHeartFX : public EntityFX
{
public:
    EntityHeartFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    EntityHeartFX(World* world, double d, double d1, double d2, double d3, double d4, double d5, float f);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;

private:
    float particleScaleOverTime;
};

} // namespace RevisionEngine
