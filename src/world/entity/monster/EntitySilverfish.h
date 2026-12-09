#pragma once

#include "world/entity/EntityMob.h"

#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

// Silverfish mob that hides in stone blocks.
class EntitySilverfish : public EntityMob
{
public:
    explicit EntitySilverfish(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    bool canTriggerWalking() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void onUpdate() override;
    float getBlockPathWeight(int i, int j, int k) override;
    bool getCanSpawnHere() override;
    EnumCreatureAttribute getCreatureAttribute() const override;

protected:
    void entityInit() override;
    Entity* findPlayerToAttack() override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    void attackEntity(Entity* entity, float f) override;
    void updateEntityActionState() override;
    void func_41002_a(int i, int j, int k, int l) override;
    int getDropItemId() override;
    bool func_40147_Y() override;

private:
    int field_35189_a;
};

} // namespace RevisionEngine

