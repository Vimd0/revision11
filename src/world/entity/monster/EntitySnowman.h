#pragma once

#include "world/entity/monster/EntitySnowmanBase.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class EntityPlayer;

// Snow golem that throws snowballs at monsters.
class EntitySnowman : public EntitySnowmanBase
{
public:
    explicit EntitySnowman(World* world);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    void onLivingUpdate() override;
    std::string getEntityTexture() override;
    bool interact(EntityPlayer* entityplayer) override;
    bool getSheared();
    void setSheared(bool flag);

protected:
    void entityInit() override;
    void attackEntity(Entity* entity, float f) override;
    int getDropItemId() override;
    void dropFewItems(bool flag, int i) override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;

private:
    bool sheared;
};

} // namespace RevisionEngine
