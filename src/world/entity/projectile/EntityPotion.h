#pragma once

#include "world/entity/projectile/EntityThrowable.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine::util
{
class MovingObjectPosition;
}

namespace RevisionEngine
{

// Thrown splash potion that applies effects on impact.
class EntityPotion : public EntityThrowable
{
public:
    EntityPotion(World* world);
    EntityPotion(World* world, EntityLiving* entityliving);
    EntityPotion(World* world, EntityLiving* entityliving, int i);
    EntityPotion(World* world, double d, double d1, double d2);
    EntityPotion(World* world, double d, double d1, double d2, int i);

    const std::string getEntityString() override;
    std::string getEntityTexture() override;
    float getShadowSize() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;

    int potionDamage;

protected:
    float func_40075_e() override;
    float func_40077_c() override;
    float func_40074_d() override;
    // A splash potion passes straight through the border continuation layer.
    bool collidesWithBorderContinuation() const override { return false; }
    void onThrowableCollision(RevisionEngine::util::MovingObjectPosition* movingobjectposition) override;

private:
    void splashEffect(RevisionEngine::util::MovingObjectPosition* movingobjectposition);
};

} // namespace RevisionEngine
