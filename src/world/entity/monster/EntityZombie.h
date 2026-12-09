#pragma once

#include "world/entity/EntityMob.h"

namespace RevisionEngine
{

// Zombie mob that attacks players and villagers.
class EntityZombie : public EntityMob
{
public:
    explicit EntityZombie(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    void onLivingUpdate() override;
    EnumCreatureAttribute getCreatureAttribute() const override;

protected:
    void entityInit() override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    int getDropItemId() override;
    void dropFewItems(bool flag, int i) override;
};

} // namespace RevisionEngine
