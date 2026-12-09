#pragma once

#include "world/entity/Entity.h"

#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class Entity;
class EntityPlayer;
class World;

// projectile with gravity/buoyancy that ray-traces its motion into
// blocks (inGround), can snag an entity it collides with (bobber), sinks a
// little when a fish bites (ticksCatchable, random.splash + bubble/splash
// particles), and is reeled in by ItemFishingRod via catchFish().
class EntityFishHook : public Entity
{
public:
    std::string texture;

    EntityFishHook(World* world);
    EntityFishHook(World* world, double d, double d1, double d2);
    EntityFishHook(World* world, EntityPlayer* entityplayer);

    void onUpdate() override;
    bool isInRangeToRenderDist(double d) override;
    void setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i) override;
    void setVelocity(double d, double d1, double d2) override;
    float getShadowSize() override;
    int catchFish();
    // Java reads entityfishhook.angler (package-private) from RenderFish.
    EntityPlayer* getAngler() const;

protected:
    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound* tag) override;
    void readEntityFromNBT(nbt::NBTTagCompound* tag) override;

private:
    void calculateVelocity(double d, double d1, double d2, float f, float f1);

    int xTile;
    int yTile;
    int zTile;
    int inTile;
    bool inGround;
    int shake;
    int ticksInGround;
    int ticksInAir;
    int ticksCatchable;
    Entity* bobber;
    int fishPosRotationIncrements;
    double fishX;
    double fishY;
    double fishZ;
    double fishYaw;
    double fishPitch;
    double velocityX;
    double velocityY;
    double velocityZ;
    EntityPlayer* angler;
};

} // namespace RevisionEngine