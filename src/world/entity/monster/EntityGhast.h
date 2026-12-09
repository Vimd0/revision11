#pragma once

#include "world/entity/EntityFlying.h"
#include "world/entity/IMob.h"

namespace RevisionEngine
{

class EntityPlayer;

// The ghast runs its own waypoint-based flight AI with no pathfinding, drifts
// through the air, and charges up fireball volleys at players it can see.
// DataWatcher slot 16 is a byte marking the "about to fire" state that onUpdate
// swaps the texture for. RenderGhast reads prevAttackCounter and field_40117_b
// (= Java attackCounter) directly.
class EntityGhast : public EntityFlying, public IMob
{
public:
    explicit EntityGhast(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    void onUpdate() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void updateEntityActionState() override;
    bool getCanSpawnHere() override;
    int getMaxSpawnedInChunk(); // Java shadows the non-virtual base method (returns 1)

    int courseChangeCooldown;
    double waypointX;
    double waypointY;
    double waypointZ;
    int prevAttackCounter;
    int field_40117_b; // Java attackCounter: fireball charge-up counter (renderer reads it)

protected:
    void entityInit() override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    float getSoundVolume() override;
    int getDropItemId() override;
    void dropFewItems(bool flag, int i) override;

private:
    bool isCourseTraversable(double d, double d1, double d2, double d3);

    Entity* targetedEntity;
    int aggroCooldown;
    bool affectionateScreamPlayed;
};

} // namespace RevisionEngine

