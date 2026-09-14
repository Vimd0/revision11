#pragma once

#include "renderer/EntityFX.h"

namespace RevisionEngine
{

class RenderEngine;

class EntityFootStepFX : public EntityFX
{
public:
    EntityFootStepFX(RenderEngine* renderengine, World* world, double d, double d1, double d2);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;
    int getFXLayer() override;

private:
    int field_27018_a;
    int field_27020_o;
    RenderEngine* currentFootSteps;
};

} // namespace RevisionEngine
