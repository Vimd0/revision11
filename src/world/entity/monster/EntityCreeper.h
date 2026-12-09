#pragma once

#include "world/entity/EntityMob.h"

namespace RevisionEngine
{

class EntityLightningBolt;
class EntitySkeleton;
class ItemStack;

// Creeper mob that swells and explodes near a player.
class EntityCreeper : public EntityMob
{
public:
    explicit EntityCreeper(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    void onUpdate() override;
    void onStruckByLightning(EntityLightningBolt* entitylightningbolt) override;
    void onDeath(DamageSource* damagesource) override;
    bool getPowered();
    float getFlashTime(float f);

protected:
    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    int getDropItemId() override;
    void attackEntity(Entity* entity, float f) override;
    void attackBlockedEntity(Entity* entity, float f) override;

private:
    int getCreeperState();
    void setCreeperState(int i);

    int lastActiveTime;
    int timeSinceIgnited;
};

} // namespace RevisionEngine
