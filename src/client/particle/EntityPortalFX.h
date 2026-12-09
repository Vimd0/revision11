#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Portal particle that drifts toward the portal centre and fades.
class EntityPortalFX : public EntityFX
{
public:
    EntityPortalFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    int getEntityBrightnessForRender(float f) override;
    float getEntityBrightness(float f) override;
    void onUpdate() override;

private:
    float portalParticleScale;
    double portalPosX;
    double portalPosY;
    double portalPosZ;
};

} // namespace RevisionEngine
