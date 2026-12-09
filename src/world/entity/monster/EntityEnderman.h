#pragma once

#include "world/entity/EntityMob.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class Block;
class EntityPlayer;

// Enderman mob that teleports and carries blocks.
class EntityEnderman : public EntityMob
{
public:
    explicit EntityEnderman(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    void onLivingUpdate() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void writeEntityToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound) override;
    double getMountedYOffset() override;

    bool isAttacking;
    Block* getCarriedBlock();
    int getCarried();
    void setCarried(int i);
    int getCarryingData();
    void setCarryingData(int i);

protected:
    void entityInit() override;
    Entity* findPlayerToAttack() override;
    int getDropItemId() override;
    void dropFewItems(bool flag, int i) override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;

private:
    bool isBetaStyle() const;
    bool shouldAttackPlayer(EntityPlayer* entityplayer);
    bool teleportRandomly();
    bool teleportToEntity(Entity* entity);
    bool teleportTo(double d, double d1, double d2);

    int teleportDelay;
    int field_35185_e;
    bool wasAngry;
};

} // namespace RevisionEngine
