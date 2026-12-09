#pragma once

#include "world/entity/EntityLiving.h"

namespace RevisionEngine
{

class DamageSource;
class DragonPart;

// Shared dragon behavior: flight, parts and targeting.
class EntityDragonBase : public EntityLiving
{
public:
    explicit EntityDragonBase(World* world);

    int getMaxHealth() override;
    virtual bool attackEntityFromPart(DragonPart* dragonpart, DamageSource* damagesource, int i);
    bool attackEntityFrom(DamageSource* damagesource, int i) override;

protected:
    void entityInit() override;
    bool superAttackFrom(DamageSource* damagesource, int i);

    int maxHealth;
};

} // namespace RevisionEngine
