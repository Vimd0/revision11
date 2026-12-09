#pragma once

#include "world/entity/animal/EntityAnimal.h"

namespace RevisionEngine
{

// Pig mob that can be saddled and bred with carrots.
class EntityPig : public EntityAnimal
{
public:
    explicit EntityPig(World* world);

    const std::string getEntityString() override;

    static const int saddleDataID = 16;

    int getMaxHealth() override;
    bool interact(EntityPlayer* entityplayer) override;
    void onLivingUpdate() override;
    void onStruckByLightning(EntityLightningBolt* entitylightningbolt) override;
    bool getSaddled();
    void setSaddled(bool flag);

protected:
    void entityInit() override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    int getDropItemId() override;
    int getExperiencePoints(EntityPlayer*) override;
    void fall(float f) override;
    EntityAnimal* spawnBabyAnimal(EntityAnimal* mate) override;
    void writeEntityToNBT(nbt::NBTTagCompound*) override;
    void readEntityFromNBT(nbt::NBTTagCompound*) override;
};

} // namespace RevisionEngine
