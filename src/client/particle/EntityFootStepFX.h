#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

class RenderEngine;

// Footprint particle that fades on the ground behind a walking entity.
class EntityFootStepFX : public EntityFX
{
public:
    EntityFootStepFX(RenderEngine* renderengine, World* world, double d, double d1, double d2, float yaw = 0.0f, float alpha = 0.2f);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;
    int getFXLayer() override;

private:
    int field_27018_a;
    int field_27020_o;
    float footprintYaw;
    float footprintAlpha;
    RenderEngine* currentFootSteps;
};

} // namespace RevisionEngine
