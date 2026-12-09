#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Enchantment table particle that floats up around the book.
class EntityEnchantmentTableParticleFX : public EntityFX
{
public:
    EntityEnchantmentTableParticleFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    int getEntityBrightnessForRender(float f) override;
    float getEntityBrightness(float f) override;
    void onUpdate() override;

private:
    float field_40107_a;
    double field_40109_aw;
    double field_40108_ax;
    double field_40106_ay;
};

} // namespace RevisionEngine
