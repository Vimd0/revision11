#pragma once

#include "world/entity/EntityWaterMob.h"

#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

// Squid mob that swims in water and drops ink sacs.
class EntitySquid : public EntityWaterMob
{
public:
    explicit EntitySquid(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void onLivingUpdate() override;
    void moveEntityWithHeading(float f, float f1) override;
    bool isInWater() override;
    bool getCanSpawnHere() override;
    bool interact(EntityPlayer* entityplayer) override;

    float prevSquishPitch;
    float squishPitch;
    float prevSquishYaw;
    float squishYaw;
    float tentacleAngle;
    float lastTentacleAngle;

protected:
    void entityInit() override;
    void updateEntityActionState() override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    float getSoundVolume() override;
    int getDropItemId() override;
    void dropFewItems(bool flag, int i) override;

private:
    float squidTimer;
    float prevSquidTimer;
    float randomMotionSpeed;
    float field_21080_l;
    float field_21079_m;
    float randomMotionVecX;
    float randomMotionVecY;
    float randomMotionVecZ;
};

} // namespace RevisionEngine

