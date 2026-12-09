#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Item pickup particle that moves from the item to the player who collects it.
class EntityPickupFX : public EntityFX
{
public:
    EntityPickupFX(World* world, Entity* entity, Entity* entity1, float f);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;
    int getFXLayer() override;

private:
    Entity* field_675_a;
    Entity* field_679_o;
    int age;
    int maxAge;
    float field_676_r;
};

} // namespace RevisionEngine
