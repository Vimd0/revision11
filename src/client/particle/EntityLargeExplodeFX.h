#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

class RenderEngine;

// Large explosion sprite that plays from the explosion texture sheet.
class EntityLargeExplodeFX : public EntityFX
{
public:
    EntityLargeExplodeFX(RenderEngine* renderengine, World* world, double d, double d1, double d2, double d3, double d4, double d5);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    int getEntityBrightnessForRender(float f) override;
    void onUpdate() override;
    int getFXLayer() override;

private:
    int field_35130_a;
    int field_35129_ay;
    RenderEngine* field_35128_az;
    float field_35131_aA;
};

} // namespace RevisionEngine
