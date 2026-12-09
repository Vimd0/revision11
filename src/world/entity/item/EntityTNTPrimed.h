#pragma once

#include "world/entity/Entity.h"

namespace RevisionEngine
{

class EntityTNTPrimed : public Entity
{
public:
    int fuse;

    EntityTNTPrimed(World* world);
    EntityTNTPrimed(World* world, double x, double y, double z);
    const std::string getEntityString() override;
    void onUpdate() override;
    bool canBeCollidedWith() override;
    float getShadowSize() override;
    void onKillCommand();

protected:
    void entityInit() override;
    bool canTriggerWalking() override;
    void writeEntityToNBT(nbt::NBTTagCompound*) override;
    void readEntityFromNBT(nbt::NBTTagCompound*) override;

private:
    void explode();
};

} // namespace RevisionEngine
