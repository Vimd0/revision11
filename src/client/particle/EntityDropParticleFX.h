#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

class Material;

// Liquid drop particle for water and lava, with the liquid colour and brightness.
class EntityDropParticleFX : public EntityFX
{
public:
    EntityDropParticleFX(World* world, double d, double d1, double d2, Material* material);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    int getEntityBrightnessForRender(float f) override;
    float getEntityBrightness(float f) override;
    void onUpdate() override;

private:
    Material* field_40103_a;
    int field_40104_aw;
};

} // namespace RevisionEngine
