#pragma once

#include "client/particle/EntityFX.h"

namespace RevisionEngine
{

// Critical hit particle that follows the entity it hits.
class EntityCrit2FX : public EntityFX
{
public:
    EntityCrit2FX(World* world, Entity* entity);
    EntityCrit2FX(World* world, Entity* entity, const std::string& s);
    void renderParticle(Tessellator* tessellator, float f, float f1, float f2, float f3, float f4, float f5) override;
    void onUpdate() override;
    int getFXLayer() override;

private:
    Entity* field_35134_a;
    int field_35133_ay;
    int field_35132_az;
    std::string field_40105_ay;
};

} // namespace RevisionEngine
