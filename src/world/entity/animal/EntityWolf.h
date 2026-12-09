#pragma once

#include "world/entity/animal/EntityAnimal.h"

#include <cstdint>
#include <string>

namespace RevisionEngine
{

class PathEntity;

// slots 16 (packed sitting/angry/tamed byte), 17 (owner name) and 18 (health
// int); taming/breeding via interact, sheep-hunting AI, wolf shaking/interest
// animation state and the pack-aggression attackEntityFrom revenge logic.
class EntityWolf : public EntityAnimal
{
public:
    explicit EntityWolf(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    std::string getEntityTexture() override;
    bool interact(EntityPlayer* entityplayer) override;
    void onLivingUpdate() override;
    void onUpdate() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void handleHealthUpdate(std::int8_t byte0) override;
    float getEyeHeight() override;
    int getVerticalFaceSpeed() override;
    int getMaxSpawnedInChunk();
    float setTailRotation();

    // DataWatcher accessors (slots 16/17).
    bool isSitting();
    void setIsSitting(bool flag);
    bool isAngry();
    void setAngry(bool flag);
    bool isTamed();
    void setIsTamed(bool flag);
    std::string getOwnerName();
    void setOwner(const std::string& s);

    // Java EntityWolf.setAttackTarget is public and EntityPlayer calls it.
    void setEntityToAttack(Entity* entity) override;

    // Wolf animation hooks consumed by ModelWolf.
    float getInterestedAngle(float partialTickTime) const;
    float getShakeAngle(float partialTickTime, float offset) const;
    bool getWolfShaking() const;
    float getShadingWhileShaking(float partialTickTime) const;

protected:
    void entityInit() override;
    bool isWheat(ItemStack* itemstack) override;
    bool canTriggerWalking() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    bool canDespawn() override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    float getSoundVolume() override;
    int getDropItemId() override;
    void updateEntityActionState() override;
    //float getSpeedModifier() override;
    bool isMovementCeased() override;
    void attackEntity(Entity* entity, float f) override;
    Entity* findPlayerToAttack() override;
    EntityAnimal* spawnBabyAnimal(EntityAnimal* mate) override;

private:
    void getPathOrWalkableBlock(Entity* entity, float f);
    void showHeartsOrSmokeFX(bool flag);

    bool looksWithInterest;
    float field_25048_b;
    float field_25054_c;
    bool isShaking;
    bool field_25052_g;
    float timeWolfIsShaking;
    float prevTimeWolfIsShaking;
};

} // namespace RevisionEngine

