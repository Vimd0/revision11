#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

class EntityHugeExplodeFX : public EntityFX
{
public:
    EntityHugeExplodeFX(World* world, double d, double d1, double d2, double d3, double d4, double d5);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;
    int getFXLayer() override;

private:
    int field_35139_a;
    int field_35138_ay;
};

} // namespace RevisionEngine
