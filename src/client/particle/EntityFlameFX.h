#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Flame particle that shrinks and rises at full brightness.
class EntityFlameFX : public EntityFX
{
public:
    EntityFlameFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    int getEntityBrightnessForRender(float f) override;
    float getEntityBrightness(float f) override;
    void onUpdate() override;

private:
    float field_672_a;
};

} // namespace RevisionEngine
