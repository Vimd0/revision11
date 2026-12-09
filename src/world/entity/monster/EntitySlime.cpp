#include "world/entity/monster/EntitySlime.h"

#include "world/level/chunk/Chunk.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/DamageSource.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntitySlime::EntitySlime(World* world) : EntityLiving(world), squishFactor(0.0f), squishAmount(0.0f), prevSquishAmount(0.0f), slimeJumpDelay(0)
{
    texture = "/mob/slime.png";
    yOffset = 0.0f;
    entityInit();
    int i = 1 << rand->nextInt(3);
    slimeJumpDelay = rand->nextInt(20) + 10;
    setSlimeSize(i);
    experienceValue = i;
}

const std::string EntitySlime::getEntityString()
{
    return "Slime";
}

void EntitySlime::entityInit()
{
    EntityLiving::entityInit();
    dataWatcher->addObject(16, static_cast<std::int32_t>(1));
}

void EntitySlime::setSlimeSize(int i)
{
    dataWatcher->updateObject(16, static_cast<std::int32_t>(i));
    setSize(0.6f * (float)i, 0.6f * (float)i);
    setPosition(posX, posY, posZ);
    setEntityHealth(getMaxHealth());
}

int EntitySlime::getMaxHealth()
{
    int i = getSlimeSize();
    return i * i;
}

int EntitySlime::getSlimeSize()
{
    return dataWatcher->getWatchableObjectInt(16);
}

void EntitySlime::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityLiving::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setInteger("Size", getSlimeSize() - 1);
}

void EntitySlime::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityLiving::readEntityFromNBT(nbttagcompound);
    setSlimeSize(nbttagcompound->getInteger("Size") + 1);
}

std::string EntitySlime::func_40135_ac()
{
    return "slime";
}

std::string EntitySlime::func_40138_aj()
{
    return "mob.slime";
}

void EntitySlime::onUpdate()
{
    if (!worldObj->multiplayerWorld && worldObj->difficultySetting == 0 && getSlimeSize() > 0)
    {
        isDead = true;
    }
    squishAmount += (squishFactor - squishAmount) * 0.5f;
    prevSquishAmount = squishAmount;
    bool flag = onGround;
    EntityLiving::onUpdate();
    if (onGround && !flag)
    {
        int i = getSlimeSize();
        for (int j = 0; j < i * 8; j++)
        {
            float f = rand->nextFloat() * 3.1415927410125732f * 2.0f;
            float f1 = rand->nextFloat() * 0.5f + 0.5f;
            float f2 = MathHelper::sin(f) * (float)i * 0.5f * f1;
            float f3 = MathHelper::cos(f) * (float)i * 0.5f * f1;
            worldObj->spawnParticle(func_40135_ac(), posX + (double)f2, boundingBox->minY, posZ + (double)f3, 0.0, 0.0, 0.0);
        }
        if (func_40134_ak())
        {
            worldObj->playSoundAtEntity(this, func_40138_aj(), getSoundVolume(), ((rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f) / 0.8f);
        }
        squishFactor = -0.5f;
    }
    func_40136_ag();
}

void EntitySlime::updateEntityActionState()
{
    despawnEntity();
    EntityPlayer* entityplayer = worldObj->getClosestVulnerablePlayerToEntity(this, 16.0);
    if (entityplayer != nullptr)
    {
        faceEntity(entityplayer, 10.0f, 20.0f);
    }
    if (onGround && slimeJumpDelay-- <= 0)
    {
        slimeJumpDelay = getJumpDelay();
        if (entityplayer != nullptr)
        {
            slimeJumpDelay /= 3;
        }
        isJumping = true;
        if (func_40133_ao())
        {
            worldObj->playSoundAtEntity(this, func_40138_aj(), getSoundVolume(), ((rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f) * 0.8f);
        }
        squishFactor = 1.0f;
        moveStrafing = 1.0f - rand->nextFloat() * 2.0f;
        moveForward = static_cast<float>(1 * getSlimeSize());
    }
    else
    {
        isJumping = false;
        if (onGround)
        {
            moveStrafing = 0.0f;
            moveForward = 0.0f;
        }
    }
}

void EntitySlime::func_40136_ag()
{
    squishFactor *= 0.6f;
}

int EntitySlime::getJumpDelay()
{
    return rand->nextInt(20) + 10;
}

EntitySlime* EntitySlime::func_40132_ae()
{
    return new EntitySlime(worldObj);
}

void EntitySlime::setEntityDead()
{
    int i = getSlimeSize();
    if (!worldObj->multiplayerWorld && i > 1 && getEntityHealth() <= 0)
    {
        int j = 2 + rand->nextInt(3);
        for (int k = 0; k < j; k++)
        {
            float f = (((float)(k % 2) - 0.5f) * (float)i) / 4.0f;
            float f1 = (((float)(k / 2) - 0.5f) * (float)i) / 4.0f;
            EntitySlime* entityslime = func_40132_ae();
            entityslime->setSlimeSize(i / 2);
            entityslime->setLocationAndAngles(posX + (double)f, posY + 0.5, posZ + (double)f1, rand->nextFloat() * 360.0f, 0.0f);
            worldObj->spawnEntityInWorld(entityslime);
        }
    }
    Entity::setEntityDead();
}

void EntitySlime::onCollideWithPlayer(EntityPlayer* entityplayer)
{
    if (func_40137_ah())
    {
        int i = getSlimeSize();
        if (canEntityBeSeen(entityplayer) && (double)getDistanceToEntity(entityplayer) < 0.59999999999999998 * (double)i && entityplayer->attackEntityFrom(DamageSource::causeMobDamage(this), func_40130_ai()))
        {
            worldObj->playSoundAtEntity(this, "mob.slimeattack", 1.0f, (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f);
        }
    }
}

bool EntitySlime::func_40137_ah()
{
    return getSlimeSize() > 1;
}

int EntitySlime::func_40130_ai()
{
    return getSlimeSize();
}

std::string EntitySlime::getHurtSound()
{
    return "mob.slime";
}

std::string EntitySlime::getDeathSound()
{
    return "mob.slime";
}

int EntitySlime::getDropItemId()
{
    if (getSlimeSize() == 1)
    {
        return Item::slimeBall->shiftedIndex;
    }
    else
    {
        return 0;
    }
}

bool EntitySlime::getCanSpawnHere()
{
    Chunk* chunk = worldObj->getChunkFromBlockCoords(MathHelper::floor_double(posX), MathHelper::floor_double(posZ));
    if ((getSlimeSize() == 1 || worldObj->difficultySetting > 0) && rand->nextInt(10) == 0 && chunk->getRandomWithSeed(0x3ad8025fLL)->nextInt(10) == 0 && posY < 40.0)
    {
        return EntityLiving::getCanSpawnHere();
    }
    else
    {
        return false;
    }
}

float EntitySlime::getSoundVolume()
{
    return 0.4f * (float)getSlimeSize();
}

int EntitySlime::getVerticalFaceSpeed()
{
    return 0;
}

bool EntitySlime::func_40133_ao()
{
    return getSlimeSize() > 1;
}

bool EntitySlime::func_40134_ak()
{
    return getSlimeSize() > 2;
}

} // namespace RevisionEngine

