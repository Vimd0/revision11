#pragma once

#include "world/entity/monster/EntityZombie.h"

namespace RevisionEngine
{

class ItemStack;

// Zombie pigman that turns hostile when attacked.
class EntityPigZombie : public EntityZombie
{
public:
    explicit EntityPigZombie(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    void onUpdate() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    bool getCanSpawnHere() override;
    ItemStack* getHeldItem() override;
    int getAttackTime() const override;

protected:
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    void dropFewItems(bool flag, int i) override;
    int getDropItemId() override;
    Entity* findPlayerToAttack() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;

private:
    void becomeAngryAt(Entity* entity);

    int angerLevel;
    int randomSoundDelay;
    int stunTime;
};

} // namespace RevisionEngine
