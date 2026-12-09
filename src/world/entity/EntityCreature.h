#pragma once

#include "world/entity/EntityLiving.h"

namespace RevisionEngine
{

class PathEntity;
// Living entity with pathfinding and a move target.
class EntityCreature : public EntityLiving
{
public:
    EntityCreature(World* world);

    bool getCanSpawnHere() override;
    virtual float getBlockPathWeight(int i, int j, int k);
    bool hasPath();
    void setPathToEntity(PathEntity* pathentity);
    Entity* getEntityToAttack();
    virtual void setEntityToAttack(Entity* entity);

protected:
    virtual bool isMovementCeased();
    void updateEntityActionState() override;
    void updateWanderPath();
    virtual void attackEntity(Entity* entity, float f);
    virtual void attackBlockedEntity(Entity* entity, float f);
    virtual Entity* findPlayerToAttack();
    float getSpeedModifier() override;

    Entity* entityToAttack;
    bool hasAttacked;
    int fleeingTick;

private:
    PathEntity* pathToEntity;
};

} // namespace RevisionEngine

