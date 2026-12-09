#include "world/entity/EntityVillager.h"

#include "world/entity/DataWatcher.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityVillager::EntityVillager(World* world) : EntityVillager(world, 0)
{
}

EntityVillager::EntityVillager(World* world, int i) : EntityCreature(world)
{
    entityInit();
    setProfession(i);
    setTextureByProfession();
    moveSpeed = 0.5f;
    setSize(0.6f, 1.8f);
    experienceValue = 0;
    setEntityHealth(getMaxHealth());
}

const std::string EntityVillager::getEntityString()
{
    return "Villager";
}

void EntityVillager::entityInit()
{
    EntityLiving::entityInit();
    dataWatcher->addObject(16, static_cast<std::int32_t>(0));
}

int EntityVillager::getMaxHealth()
{
    return 20;
}

bool EntityVillager::interact(EntityPlayer*)
{
    return false;
}

int EntityVillager::getProfession()
{
    return dataWatcher->getWatchableObjectInt(16);
}

void EntityVillager::setProfession(int i)
{
    dataWatcher->updateObject(16, static_cast<std::int32_t>(i));
    setTextureByProfession();
}

void EntityVillager::finalizeMobSpawn()
{
    // Rolls a random profession for mobs created by a spawn egg.
    // The roll is widened by one so a villager with no profession
    // (the otherwise-unused villager.png texture) can also appear.
    setProfession(rand->nextInt(6) - 1);
}

std::string EntityVillager::getLivingSound()
{
    return "mob.villager.default";
}

std::string EntityVillager::getHurtSound()
{
    return "mob.villager.defaulthurt";
}

std::string EntityVillager::getDeathSound()
{
    return "mob.villager.defaultdeath";
}

bool EntityVillager::canDespawn()
{
    return false;
}

int EntityVillager::getExperiencePoints(EntityPlayer* entityplayer)
{
    (void)entityplayer;
    return 0;
}

void EntityVillager::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityCreature::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setInteger("Profession", getProfession());
}

void EntityVillager::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityCreature::readEntityFromNBT(nbttagcompound);
    setProfession(nbttagcompound->getInteger("Profession"));
    setTextureByProfession();
}

void EntityVillager::setTextureByProfession()
{
    int i = getProfession();
    texture = "/mob/villager/villager.png";
    if (i == 0)
    {
        texture = "/mob/villager/farmer.png";
    }
    if (i == 1)
    {
        texture = "/mob/villager/librarian.png";
    }
    if (i == 2)
    {
        texture = "/mob/villager/priest.png";
    }
    if (i == 3)
    {
        texture = "/mob/villager/smith.png";
    }
    if (i == 4)
    {
        texture = "/mob/villager/butcher.png";
    }
}

} // namespace RevisionEngine
