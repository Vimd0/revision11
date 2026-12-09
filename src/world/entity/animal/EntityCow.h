#pragma once

#include "world/entity/animal/EntityAnimal.h"

namespace RevisionEngine
{

// Cow mob that gives milk and breeds with wheat.
class EntityCow : public EntityAnimal
{
public:
    explicit EntityCow(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    bool interact(EntityPlayer* entityplayer) override;

protected:
    void entityInit() override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    float getSoundVolume() override;
    void dropFewItems(bool flag, int i) override;
    int getExperiencePoints(EntityPlayer*) override;
    EntityAnimal* spawnBabyAnimal(EntityAnimal* mate) override;
};

} // namespace RevisionEngine
