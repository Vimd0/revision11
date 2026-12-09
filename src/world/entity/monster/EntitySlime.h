#pragma once

#include "world/entity/EntityLiving.h"
#include "world/entity/IMob.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

// IMob directly (NOT EntityMob): slimes run their own hop-based AI with no
// pathfinding. The squish animation fields are public because the renderer
// drives the squash-and-stretch off them. squishFactor (Java field_40139_a)
// is the raw jump/land target; squishAmount (field_768_a) is smoothed toward
// it each frame; prevSquishAmount (field_767_b) snapshots the post-smoothing
// value for the renderer's partial-tick interpolation.
class EntitySlime : public EntityLiving, public IMob
{
public:
    explicit EntitySlime(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    void setSlimeSize(int i); // Java setSizeAndUpdate: updates dataWatcher, bounding box and health
    int getSlimeSize();
    void onUpdate() override;
    void setEntityDead() override; // Java split-on-death: spawns child slimes
    void onCollideWithPlayer(EntityPlayer* entityplayer) override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    bool getCanSpawnHere() override;

    float squishFactor;       // Java field_40139_a (raw target)
    float squishAmount;       // Java field_768_a (smoothed current)
    float prevSquishAmount;   // Java field_767_b

protected:
    void entityInit() override;
    void updateEntityActionState() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    virtual int getDropItemId();
    virtual int getJumpDelay();      // Java func_40131_af
    virtual float getSoundVolume();  // Java getSoundVolume (virtual in base)
    int getVerticalFaceSpeed() override;
    virtual std::string func_40135_ac();  // particle name ("slime")
    virtual std::string func_40138_aj();  // jump/land sound ("mob.slime")
    virtual void func_40136_ag();         // squishFactor decay
    virtual bool func_40133_ao();         // jump sound gate (size > 1)
    virtual bool func_40134_ak();         // land sound gate (size > 2)
    virtual bool func_40137_ah();         // contact-damage gate (size > 1)
    virtual int func_40130_ai();          // contact-damage amount (size)
    virtual EntitySlime* func_40132_ae(); // factory for child on death (Java new EntitySlime)

private:
    int slimeJumpDelay;
};

} // namespace RevisionEngine

