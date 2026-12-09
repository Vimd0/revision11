#pragma once

#include "world/entity/Entity.h"

#include <string>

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

class DamageSource;
class EntityLiving;
class World;

// Constant normalized acceleration thrust with no gravity, ray
// traced block + entity collision, a 1.0 flaming explosion and 4 damage on
// impact, and it burns while alive (setFire(1) each tick).
class EntityFireball : public Entity
{
public:
    std::string texture;

    EntityFireball(World* world);
    EntityFireball(World* world, double x, double y, double z, double motX, double motY, double motZ);
    EntityFireball(World* world, EntityLiving* shootingEntity, double d, double d1, double d2);

    const std::string getEntityString() override;
    void onUpdate() override;
    bool attackEntityFrom(DamageSource* ds, int amount) override;
    bool canBeCollidedWith() override;
    bool isInRangeToRenderDist(double d) override;
    float getShadowSize() override;
    float getEntityBrightness(float f) override;
    int getEntityBrightnessForRender(float f) override;
    virtual float getCollisionBorderSize();

    virtual std::string getTrailParticleName() const;
    virtual bool shouldBurn() const;

public:
    EntityLiving* shootingEntity;
    double accelerationX;
    double accelerationY;
    double accelerationZ;

protected:
    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound* tag) override;
    void readEntityFromNBT(nbt::NBTTagCompound* tag) override;
    virtual void onFireballImpact(RevisionEngine::util::MovingObjectPosition* movingobjectposition);

private:
    int xTile, yTile, zTile;
    int inTile;
    bool inGround;
    int ticksAlive;
    int ticksInAir;
};

} // namespace RevisionEngine

