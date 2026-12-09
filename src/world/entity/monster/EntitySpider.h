#pragma once

#include "world/entity/EntityMob.h"

namespace RevisionEngine
{

class EntityLiving;
class PotionEffect;

// Spider mob that can climb walls.
class EntitySpider : public EntityMob
{
public:
    explicit EntitySpider(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    bool func_40126_a(PotionEffect* potioneffect) override;
    EnumCreatureAttribute getCreatureAttribute() const override;
    virtual float spiderScaleAmount();
    double getMountedYOffset() override;
    bool canTriggerWalking() override;
    bool isOnLadder() override;
    void setInWeb() override;

protected:
    void entityInit() override;
    void onUpdate() override;
    Entity* findPlayerToAttack() override;
    void attackEntity(Entity* entity, float f) override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    int getDropItemId() override;
    void dropFewItems(bool flag, int i) override;

private:
    bool func_40149_l_();
    void func_40148_a(bool flag);
};

} // namespace RevisionEngine
