#pragma once

#include "world/entity/EntityMob.h"

namespace RevisionEngine
{

// Giant zombie: a scaled zombie without special behavior.
class EntityGiantZombie : public EntityMob
{
public:
    explicit EntityGiantZombie(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    bool getCanSpawnHere() override;
    void onDeath(DamageSource* damagesource) override;
    float getBlockPathWeight(int i, int j, int k) override;

protected:
    void entityInit() override;
};

} // namespace RevisionEngine
