#pragma once

#include "world/entity/Entity.h"

namespace RevisionEngine
{

// Falling sand or gravel that lands as a block.
class EntityFallingSand : public Entity
{
public:
    int blockID;
    int metadata;
    int fallTime;

    EntityFallingSand(World* world, double x, double y, double z, int blockID);
    EntityFallingSand(World* world, double x, double y, double z, int blockID, int metadata);
    const std::string getEntityString() override;
    void onUpdate() override;
    bool canBeCollidedWith() override;
    float getShadowSize() override;
    int getBlockID() const;

protected:
    void entityInit() override;
    bool canTriggerWalking() override;
    void writeEntityToNBT(nbt::NBTTagCompound*) override;
    void readEntityFromNBT(nbt::NBTTagCompound*) override;

private:
    void doBlockCollisions();
};

} // namespace RevisionEngine
