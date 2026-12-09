#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

class EntitySpellParticleFX : public EntityFX
{
public:
    EntitySpellParticleFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;
    void func_40110_b(int i);

private:
    int field_40111_a;
};

} // namespace RevisionEngine
