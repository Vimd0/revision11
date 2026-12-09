#pragma once

#include "world/entity/Entity.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine::util
{
class AxisAlignedBB;
}

namespace RevisionEngine
{

class EntityPlayer;
// Boat entity that carries players across water.
class EntityBoat : public Entity
{
public:
    EntityBoat(World* world);
    EntityBoat(World* world, double d, double d1, double d2);

    const std::string getEntityString() override;
    void onUpdate() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void performHurtAnimation() override;
    bool canBeCollidedWith() override;
    bool canBePushed() override;
    void setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i) override;
    void setVelocity(double d, double d1, double d2) override;
    float getShadowSize() override;
    void updateRiderPosition() override;
    double getMountedYOffset() override;
    bool interact(EntityPlayer* entityplayer) override;
    RevisionEngine::util::AxisAlignedBB* getCollisionBox(Entity* entity) override;
    RevisionEngine::util::AxisAlignedBB* getBoundingBox() override;

    void setDamageTaken(int i);
    int getDamageTaken();
    void setTimeSinceHit(int i);
    int getTimeSinceHit();
    void setForwardDirection(int i);
    int getForwardDirection();

protected:
    bool canTriggerWalking() override;
    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;

private:
    int boatPosRotationIncrements;
    double boatX;
    double boatY;
    double boatZ;
    double boatYaw;
    double boatPitch;
    double velocityX;
    double velocityY;
    double velocityZ;
};

} // namespace RevisionEngine

