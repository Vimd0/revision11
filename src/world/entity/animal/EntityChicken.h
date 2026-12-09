#pragma once

#include "world/entity/animal/EntityAnimal.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class ItemStack;

// Chicken mob that lays eggs and breeds with seeds.
class EntityChicken : public EntityAnimal
{
public:
    explicit EntityChicken(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    bool isWheat(ItemStack* itemstack) override;
    void onLivingUpdate() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;

    bool field_753_a;
    float field_752_b;
    float destPos;
    float prevDestPos;
    float field_756_e;
    float field_755_h;
    int timeUntilNextEgg;

protected:
    void entityInit() override;
    void fall(float f) override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    int getDropItemId() override;
    void dropFewItems(bool flag, int i) override;
    EntityAnimal* spawnBabyAnimal(EntityAnimal* entityanimal) override;
};

} // namespace RevisionEngine

