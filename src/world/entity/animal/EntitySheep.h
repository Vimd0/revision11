#pragma once

#include "world/entity/animal/EntityAnimal.h"

namespace RevisionEngine
{

// Sheep mob that can be sheared and dyed.
class EntitySheep : public EntityAnimal
{
public:
    explicit EntitySheep(World* world);

    const std::string getEntityString() override;

    static const int fleeceColorDataID = 16;
    static const float fleeceColorTable[16][3];

    int field_44004_b;

    int getMaxHealth() override;
    bool interact(EntityPlayer* entityplayer) override;
    void onLivingUpdate() override;
    void finalizeMobSpawn() override;
    void handleHealthUpdate(std::int8_t byte0) override;
    void updateEntityActionState() override;
    bool getSheared();
    void setSheared(bool flag);
    int getFleeceColor();
    void setFleeceColor(int i);
    float func_44003_c(float f);
    float func_44002_d(float f);
    static int getRandomFleeceColor(RevisionEngine::util::Random* random);

protected:
    void entityInit() override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    void dropFewItems(bool flag, int i) override;
    int getExperiencePoints(EntityPlayer*) override;
    void jump() override;
    bool isMovementCeased() override;
    EntityAnimal* spawnBabyAnimal(EntityAnimal* mate) override;
    void writeEntityToNBT(nbt::NBTTagCompound*) override;
    void readEntityFromNBT(nbt::NBTTagCompound*) override;
};

} // namespace RevisionEngine
