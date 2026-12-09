#pragma once

#include "world/entity/EntityCreature.h"

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

class EntityPlayer;

// Villager mob with a profession and trade offers.
class EntityVillager : public EntityCreature
{
public:
    explicit EntityVillager(World* world);
    EntityVillager(World* world, int i);

    const std::string getEntityString() override;
    int getMaxHealth() override;
    bool interact(EntityPlayer* entityplayer) override;
    int getProfession();
    void setProfession(int i);
    void finalizeMobSpawn() override;

protected:
    void entityInit() override;
    std::string getLivingSound() override;
    std::string getHurtSound() override;
    std::string getDeathSound() override;
    bool canDespawn() override;
    int getExperiencePoints(EntityPlayer* entityplayer) override;
    void writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound) override;
    void readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound) override;

private:
    void setTextureByProfession();
};

} // namespace RevisionEngine
