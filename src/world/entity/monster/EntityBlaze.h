#pragma once

#include "world/entity/EntityMob.h"

#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

// Blaze mob that flies and shoots fireballs.
class EntityBlaze : public EntityMob
{
public:
    explicit EntityBlaze(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void onDeath(DamageSource* damagesource) override;
    int getEntityBrightnessForRender(float f) override;
    float getEntityBrightness(float f) override;
    void onLivingUpdate() override;
    bool isBurning();
    bool func_40151_ac();
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;

protected:
    void entityInit() override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    void attackEntity(Entity* entity, float f) override;
    void fall(float f) override;
    int getDropItemId() override;
    void dropFewItems(bool flag, int i) override;
    bool func_40147_Y() override;

private:
    void func_40150_a(bool flag);

    float heightOffset;
    int heightOffsetUpdateTime;
    int field_40152_d;
};

} // namespace RevisionEngine

