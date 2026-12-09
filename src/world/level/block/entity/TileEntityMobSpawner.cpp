#include "world/level/block/entity/TileEntityMobSpawner.h"

#include "nbt/NBTTagCompound.h"
#include "world/entity/Entity.h"
#include "world/entity/monster/EntityCaveSpider.h"
#include "world/entity/animal/EntityCow.h"
#include "world/entity/EntityList.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/monster/EntityMagmaCube.h"
#include "world/entity/animal/EntityMooshroom.h"
#include "world/entity/monster/EntityPigZombie.h"
#include "world/entity/monster/EntitySlime.h"
#include "world/entity/monster/EntitySpider.h"
#include "world/entity/monster/EntityZombie.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/Random.h"

#include <typeinfo>
#include <vector>

namespace RevisionEngine
{

namespace
{

bool isAssignableFrom(const Entity* spawned, const Entity* other)
{
    if (typeid(*spawned) == typeid(*other))
    {
        return true;
    }
    if (dynamic_cast<const EntityZombie*>(spawned) != nullptr && dynamic_cast<const EntityPigZombie*>(other) != nullptr)
    {
        return true;
    }
    if (dynamic_cast<const EntityCow*>(spawned) != nullptr && dynamic_cast<const EntityMooshroom*>(other) != nullptr)
    {
        return true;
    }
    if (dynamic_cast<const EntitySpider*>(spawned) != nullptr && dynamic_cast<const EntityCaveSpider*>(other) != nullptr)
    {
        return true;
    }
    if (dynamic_cast<const EntitySlime*>(spawned) != nullptr && dynamic_cast<const EntityMagmaCube*>(other) != nullptr)
    {
        return true;
    }
    return false;
}

} // namespace

TileEntityMobSpawner::TileEntityMobSpawner()
{
    delay = -1;
    yaw = 0.0;
    yaw2 = 0.0;
    mobID = "Pig";
    delay = 20;
}

std::string TileEntityMobSpawner::getMobID()
{
    return mobID;
}

void TileEntityMobSpawner::setMobID(const std::string& s)
{
    mobID = s;
}

bool TileEntityMobSpawner::anyPlayerInRange()
{
    return worldObj->getClosestPlayer((double)xCoord + 0.5, (double)yCoord + 0.5, (double)zCoord + 0.5, 16.0) != nullptr;
}

void TileEntityMobSpawner::updateEntity()
{
    yaw2 = yaw;
    if (!anyPlayerInRange())
    {
        return;
    }
    double d = (float)xCoord + worldObj->rand->nextFloat();
    double d1 = (float)yCoord + worldObj->rand->nextFloat();
    double d2 = (float)zCoord + worldObj->rand->nextFloat();
    worldObj->spawnParticle("smoke", d, d1, d2, 0.0, 0.0, 0.0);
    worldObj->spawnParticle("flame", d, d1, d2, 0.0, 0.0, 0.0);
    for (yaw += 1000.0 / ((float)delay + 200.0); yaw > 360.0;)
    {
        yaw -= 360.0;
        yaw2 -= 360.0;
    }

    if (!worldObj->multiplayerWorld)
    {
        if (delay == -1)
        {
            updateDelay();
        }
        if (delay > 0)
        {
            delay--;
            return;
        }
        int byte0 = 4;
        for (int i = 0; i < byte0; i++)
        {
            EntityLiving* entityliving = dynamic_cast<EntityLiving*>(EntityList::createEntityInWorld(mobID, worldObj));
            if (entityliving == nullptr)
            {
                return;
            }
            int j = 0;
            std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(nullptr, RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(xCoord, yCoord, zCoord, xCoord + 1, yCoord + 1, zCoord + 1)->expand(8.0, 4.0, 8.0));
            for (std::size_t k = 0; k < list.size(); k++)
            {
                if (isAssignableFrom(entityliving, list[k]))
                {
                    j++;
                }
            }
            if (j >= 6)
            {
                updateDelay();
                return;
            }
            double d3 = (double)xCoord + (worldObj->rand->nextDouble() - worldObj->rand->nextDouble()) * 4.0;
            double d4 = (yCoord + worldObj->rand->nextInt(3)) - 1;
            double d5 = (double)zCoord + (worldObj->rand->nextDouble() - worldObj->rand->nextDouble()) * 4.0;
            entityliving->setLocationAndAngles(d3, d4, d5, worldObj->rand->nextFloat() * 360.0f, 0.0f);
            if (entityliving->getCanSpawnHere())
            {
                worldObj->spawnEntityInWorld(entityliving);
                worldObj->playAuxSFX(2004, xCoord, yCoord, zCoord, 0);
                entityliving->spawnExplosionParticle();
                updateDelay();
            }
        }
    }
    TileEntity::updateEntity();
}

void TileEntityMobSpawner::updateDelay()
{
    delay = 200 + worldObj->rand->nextInt(600);
}

void TileEntityMobSpawner::readFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    TileEntity::readFromNBT(nbttagcompound);
    mobID = nbttagcompound->getString("EntityId");
    delay = nbttagcompound->getShort("Delay");
}

void TileEntityMobSpawner::writeToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setString("id", "MobSpawner");
    TileEntity::writeToNBT(nbttagcompound);
    nbttagcompound->setString("EntityId", mobID);
    nbttagcompound->setShort("Delay", (std::int16_t)delay);
}

} // namespace RevisionEngine
