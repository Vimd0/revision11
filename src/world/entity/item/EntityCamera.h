#pragma once

#include <string>

#include "world/entity/EntityLiving.h"

namespace RevisionEngine
{

// Camera entity that takes a picture, then removes itself.
class EntityCamera : public EntityLiving
{
public:
    static constexpr int Countdown = 80;

    int countdown;
    Entity* owner;
    bool activated;

    explicit EntityCamera(World* world);
    EntityCamera(World* world, Entity* owner);
    ~EntityCamera() override = default;

    const std::string getEntityString() override;
    int getMaxHealth() override;
    void onUpdate() override;
    bool interact(EntityPlayer* entityplayer) override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    bool canBeCollidedWith() override;
    bool canBePushed() override;
    float getShadowSize() override;
    bool addEntityID(nbt::NBTTagCompound* nbttagcompound) override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;

protected:
    void entityInit() override;
    bool canTriggerWalking() override;
};

} // namespace RevisionEngine
