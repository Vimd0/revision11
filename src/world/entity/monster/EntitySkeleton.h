#pragma once

#include "world/entity/EntityMob.h"

namespace RevisionEngine
{

class ItemStack;

// Skeleton mob that shoots arrows.
class EntitySkeleton : public EntityMob
{
public:
    explicit EntitySkeleton(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    void onLivingUpdate() override;
    void onDeath(DamageSource* damagesource) override;
    EnumCreatureAttribute getCreatureAttribute() const override;
    ItemStack* getHeldItem() override;

protected:
    void entityInit() override;
    void attackEntity(Entity* entity, float f) override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    int getDropItemId() override;
    void dropFewItems(bool flag, int i) override;
};

} // namespace RevisionEngine
