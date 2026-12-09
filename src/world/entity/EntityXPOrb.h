#pragma once

#include "world/entity/Entity.h"

namespace RevisionEngine
{

// Experience orb dropped by mobs, mining and smelting.
class EntityXPOrb : public Entity
{
public:
    EntityXPOrb(World* world, double x, double y, double z, int xpValue);
    explicit EntityXPOrb(World* world);

    int xpColor;
    int xpOrbAge;
    int unusedPickupCooldown;

    const std::string getEntityString() override;
    void onUpdate() override;
    bool handleWaterMovement() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    void onCollideWithPlayer(EntityPlayer* entityplayer) override;
    int getEntityBrightnessForRender(float f) override;
    int getTextureByXP() const;
    static int getXPSplit(int i);

protected:
    bool canTriggerWalking() override;
    void dealFireDamage(int i) override;
    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;

private:
    int xpOrbHealth;
    int xpValue;
};

} // namespace RevisionEngine