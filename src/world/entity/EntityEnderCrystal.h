#pragma once

#include "world/entity/Entity.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class DamageSource;

// The immobile crystal on top of the obsidian pillars in The End: collidable, non-pushable and unaffected by
// terrain. Java pops it when struck by fire/explosion damage, destroying it and triggering an explosion.
class EntityEnderCrystal : public Entity
{
public:
    explicit EntityEnderCrystal(World* world);
    EntityEnderCrystal(World* world, double d, double d1, double d2);

    const std::string getEntityString() override;
    void onUpdate() override;
    float getShadowSize() override;
    bool canBeCollidedWith() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    std::string getEntityTexture() override;

    int field_41032_a;
    int field_41031_b;

protected:
    bool canTriggerWalking() override;
    void entityInit() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
};

} // namespace RevisionEngine
