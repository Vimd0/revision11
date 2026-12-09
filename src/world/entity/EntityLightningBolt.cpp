#include "world/entity/EntityLightningBolt.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/entity/Entity.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

#include <vector>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityLightningBolt::EntityLightningBolt(World* world, double d, double d1, double d2) : EntityWeatherEffect(world), lightningState(2), boltVertex(rand->nextLong())
{
    boltLivingTime = rand->nextInt(3) + 1;
    setLocationAndAngles(d, d1, d2, 0.0f, 0.0f);
    setSize(0.0f, 0.0f);
    noClip = true;
    if (world->difficultySetting >= 2
        && world->doChunksNearChunkExist(MathHelper::floor_double(d), MathHelper::floor_double(d1), MathHelper::floor_double(d2), 10))
    {
        int i = MathHelper::floor_double(d);
        int k = MathHelper::floor_double(d1);
        int i1 = MathHelper::floor_double(d2);
        if (world->getBlockId(i, k, i1) == 0 && Block::fire->canPlaceBlockAt(world, i, k, i1))
        {
            world->setBlockWithNotify(i, k, i1, Block::fire->blockID);
        }
        for (int j = 0; j < 4; j++)
        {
            int l = (MathHelper::floor_double(d) + rand->nextInt(3)) - 1;
            int j1 = (MathHelper::floor_double(d1) + rand->nextInt(3)) - 1;
            int k1 = (MathHelper::floor_double(d2) + rand->nextInt(3)) - 1;
            if (world->getBlockId(l, j1, k1) == 0 && Block::fire->canPlaceBlockAt(world, l, j1, k1))
            {
                world->setBlockWithNotify(l, j1, k1, Block::fire->blockID);
            }
        }
    }
}

const std::string EntityLightningBolt::getEntityString()
{
    return "LightningBolt";
}

void EntityLightningBolt::entityInit()
{
}

void EntityLightningBolt::onUpdate()
{
    Entity::onUpdate();
    if (lightningState == 2)
    {
        worldObj->playSoundEffect(posX, posY, posZ, "ambient.weather.thunder", 10000.0f, 0.8f + rand->nextFloat() * 0.2f);
        worldObj->playSoundEffect(posX, posY, posZ, "random.explode", 2.0f, 0.5f + rand->nextFloat() * 0.2f);
    }
    lightningState--;
    if (lightningState < 0)
    {
        if (boltLivingTime == 0)
        {
            setEntityDead();
        }
        else if (lightningState < -rand->nextInt(10))
        {
            boltLivingTime--;
            lightningState = 1;
            boltVertex = rand->nextLong();
            if (worldObj->doChunksNearChunkExist(MathHelper::floor_double(posX), MathHelper::floor_double(posY), MathHelper::floor_double(posZ), 10))
            {
                int i = MathHelper::floor_double(posX);
                int j = MathHelper::floor_double(posY);
                int k = MathHelper::floor_double(posZ);
                if (worldObj->getBlockId(i, j, k) == 0 && Block::fire->canPlaceBlockAt(worldObj, i, j, k))
                {
                    worldObj->setBlockWithNotify(i, j, k, Block::fire->blockID);
                }
            }
        }
    }
    if (lightningState >= 0)
    {
        double d = 3.0;
        std::vector<Entity*> list = worldObj->getEntitiesWithinAABBExcludingEntity(this,
            RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(posX - d, posY - d, posZ - d, posX + d, posY + 6.0 + d, posZ + d));
        for (std::size_t l = 0; l < list.size(); l++)
        {
            list[l]->onStruckByLightning(this);
        }
        worldObj->lightningFlash = 2;
    }
}

bool EntityLightningBolt::canBeCollidedWith()
{
    return false;
}

bool EntityLightningBolt::isInRangeToRenderVec3D(RevisionEngine::util::Vec3D* vec3d)
{
    (void)vec3d;
    return lightningState >= 0;
}

void EntityLightningBolt::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    (void)nbttagcompound;
}

void EntityLightningBolt::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    (void)nbttagcompound;
}

} // namespace RevisionEngine
