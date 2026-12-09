#pragma once

#include "world/entity/EntityCreature.h"

namespace RevisionEngine
{

class EntitySnowmanBase : public EntityCreature
{
public:
    EntitySnowmanBase(World* world);

    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;
    int getTalkInterval() override;

protected:
    void fall(float f) override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    bool canDespawn() override;
};

} // namespace RevisionEngine

