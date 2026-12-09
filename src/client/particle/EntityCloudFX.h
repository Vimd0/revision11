#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Cloud particle that expands and fades as it drifts.
class EntityCloudFX : public EntityFX
{
public:
    EntityCloudFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;

private:
    float field_35135_a;
};

} // namespace RevisionEngine
