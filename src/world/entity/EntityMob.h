#pragma once

#include "world/entity/EntityCreature.h"
#include "world/entity/IMob.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class DamageSource;

// despawn-by-difficulty, player-targeting, and daylight-spawn rules for all
// hostile mobs. writeEntityToNBT / readEntityFromNBT simply forward to EntityLiving (as in Java).
class EntityMob : public EntityCreature, public IMob
{
public:
    EntityMob(World* world);

    void onLivingUpdate() override;
    void onUpdate() override;
    bool attackEntityFrom(DamageSource* damagesource, int i) override;
    virtual bool attackEntityAsMob(Entity* entity); // virtual so subclasses can customize melee (Java declares it virtual)
    virtual int getAttackTime() const;
    float getBlockPathWeight(int i, int j, int k) override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    bool getCanSpawnHere() override;

protected:
    Entity* findPlayerToAttack() override;
    void attackEntity(Entity* entity, float f) override;
    virtual bool func_40147_Y(); // virtual so subclasses can customize spawn light rules (Java declares it virtual)

    int attackStrength;
};

} // namespace RevisionEngine

