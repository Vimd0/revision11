#pragma once

#include "world/entity/EntityCreature.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class EntityPlayer;
class ItemStack;
// Base animal that can breed and follows a mate.
class EntityAnimal : public EntityCreature
{
public:
    EntityAnimal(World* world);

    int getDelay();
    void setDelay(int i);
    int getInLove();
    bool canMateWith(EntityAnimal* entityanimal);
    void onLivingUpdate() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    float getBlockPathWeight(int i, int j, int k) override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    bool getCanSpawnHere() override;
    int getTalkInterval() override;
    bool interact(EntityPlayer* entityplayer) override;
    bool isChild() override;

protected:
    void entityInit() override;
    void attackEntity(Entity* entity, float f) override;
    void attackBlockedEntity(Entity* entity, float f) override;
    Entity* findPlayerToAttack() override;
    bool canDespawn() override;
    int getExperiencePoints(EntityPlayer* entityplayer) override;
    virtual bool isWheat(ItemStack* itemstack);
    virtual EntityAnimal* spawnBabyAnimal(EntityAnimal* entityanimal) = 0;

private:
    void procreate(EntityAnimal* entityanimal);

    int inLove;
    int breeding;
};

} // namespace RevisionEngine

