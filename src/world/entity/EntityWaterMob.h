#pragma once

#include "world/entity/EntityCreature.h"

namespace RevisionEngine
{

// Base for water-dwelling mobs (squid): breathes underwater, spawns anywhere
// the bounding box is clear, never counts as a passenger despawn and gives 1-3 XP on death.
class EntityWaterMob : public EntityCreature
{
public:
    EntityWaterMob(World* world);

    bool canBreatheUnderwater() override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    bool getCanSpawnHere() override;
    int getTalkInterval() override;

protected:
    bool canDespawn() override;
    int getExperiencePoints(EntityPlayer* entityplayer) override;
};

} // namespace RevisionEngine

