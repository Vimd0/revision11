#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Critical hit spark that shrinks and fades quickly.
class EntityCritFX : public EntityFX
{
public:
    EntityCritFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    EntityCritFX(World* world, double d, double d1, double d2, double d3, double d4, double d5, float f);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;

private:
    bool field_35136_ay;
    float field_35137_a;
};

} // namespace RevisionEngine
