#pragma once

#include "world/entity/Entity.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine::util
{
class MovingObjectPosition;
}

namespace RevisionEngine
{

class EntityLiving;
class World;

// Shared ballistics for snowballs, eggs, ender pearls and potions: ray-traced
// collision with blocks + entities, in-ground resting with a 1200-tick despawn, in-air drag and 0.03 gravity.
class EntityThrowable : public Entity
{
public:
    EntityThrowable(World* world);
    EntityThrowable(World* world, EntityLiving* entityliving);
    EntityThrowable(World* world, double d, double d1, double d2);

    bool isInRangeToRenderDist(double d) override;
    void setThrowableHeading(double d, double d1, double d2, float f, float f1);
    void setVelocity(double d, double d1, double d2) override;
    void onUpdate() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void onCollideWithPlayer(EntityPlayer* entityplayer) override;
    float getShadowSize() override;

protected:
    void entityInit() override;
    virtual float func_40077_c();
    virtual float func_40074_d();
    virtual float func_40075_e();
    virtual bool collidesWithBorderContinuation() const { return true; } // Whether the projectile collides with the fake continuation blocks
    virtual void onThrowableCollision(RevisionEngine::util::MovingObjectPosition* movingobjectposition) = 0;
    void launch();

    bool inGround;
    int throwableShake;
    EntityLiving* throwingEntity;

private:
    int xTile;
    int yTile;
    int zTile;
    int inTile;
    int ticksInGround;
    int ticksInAir;
};

} // namespace RevisionEngine

