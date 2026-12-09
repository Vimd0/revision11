#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Dragon breath particle that shrinks after it hits the ground.
class EntityDragonBreathFX : public EntityFX
{
public:
    EntityDragonBreathFX(World* world, double x, double y, double z, double motionX, double motionY, double motionZ);

    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;

private:
    float initialScale;
    bool hasHitGround;
};

} // namespace RevisionEngine
