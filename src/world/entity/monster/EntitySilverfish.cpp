#include "world/entity/monster/EntitySilverfish.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockSilverfish.h"
#include "world/entity/DamageSource.h"
#include "world/entity/Entity.h"
#include "world/entity/EntityDamageSource.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/Facing.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntitySilverfish::EntitySilverfish(World* world) : EntityMob(world), field_35189_a(0)
{
    entityInit();
    texture = "/mob/silverfish.png";
    setSize(0.3f, 0.7f);
    moveSpeed = 0.6f;
    attackStrength = 1;
    setEntityHealth(getMaxHealth());
}

const std::string EntitySilverfish::getEntityString()
{
    return "Silverfish";
}

int EntitySilverfish::getMaxHealth()
{
    return 8;
}

void EntitySilverfish::entityInit()
{
    EntityLiving::entityInit();
}

bool EntitySilverfish::canTriggerWalking()
{
    // Allow special step sound.
    return true;
}

Entity* EntitySilverfish::findPlayerToAttack()
{
    double d = 8.0;
    return worldObj->getClosestVulnerablePlayerToEntity(this, d);
}

std::string EntitySilverfish::getLivingSound()
{
    return "mob.silverfish.say";
}

std::string EntitySilverfish::getHurtSound()
{
    return "mob.silverfish.hit";
}

std::string EntitySilverfish::getDeathSound()
{
    return "mob.silverfish.kill";
}

bool EntitySilverfish::attackEntityFrom(DamageSource* damagesource, int i)
{
    if (field_35189_a <= 0 && dynamic_cast<EntityDamageSource*>(damagesource) != nullptr)
    {
        field_35189_a = 20;
    }
    return EntityMob::attackEntityFrom(damagesource, i);
}

void EntitySilverfish::attackEntity(Entity* entity, float f)
{
    if (attackTime <= 0 && f < 1.2f && entity->boundingBox->maxY > boundingBox->minY && entity->boundingBox->minY < boundingBox->maxY)
    {
        attackTime = 20;
        entity->attackEntityFrom(DamageSource::causeMobDamage(this), attackStrength);
    }
}

void EntitySilverfish::func_41002_a(int i, int j, int k, int l)
{
    (void)i;
    (void)j;
    (void)k;
    (void)l;
    worldObj->playSoundAtEntity(this, "mob.silverfish.step", 1.0f, 1.0f);
}

void EntitySilverfish::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityMob::writeEntityToNBT(nbttagcompound);
}

void EntitySilverfish::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityMob::readEntityFromNBT(nbttagcompound);
}

int EntitySilverfish::getDropItemId()
{
    return 0;
}

void EntitySilverfish::onUpdate()
{
    renderYawOffset = rotationYaw;
    EntityMob::onUpdate();
}

void EntitySilverfish::updateEntityActionState()
{
    EntityCreature::updateEntityActionState();
    if (worldObj->multiplayerWorld)
    {
        return;
    }
    if (field_35189_a > 0)
    {
        field_35189_a--;
        if (field_35189_a == 0)
        {
            int i = MathHelper::floor_double(posX);
            int k = MathHelper::floor_double(posY);
            int i1 = MathHelper::floor_double(posZ);
            bool flag = false;
            for (int l1 = 0; !flag && l1 <= 5 && l1 >= -5; l1 = l1 > 0 ? 0 - l1 : 1 - l1)
            {
                for (int j2 = 0; !flag && j2 <= 10 && j2 >= -10; j2 = j2 > 0 ? 0 - j2 : 1 - j2)
                {
                    for (int k2 = 0; !flag && k2 <= 10 && k2 >= -10; k2 = k2 > 0 ? 0 - k2 : 1 - k2)
                    {
                        int l2 = worldObj->getBlockId(i + j2, k + l1, i1 + k2);
                        if (l2 != ((Block*)Block::silverfish)->blockID)
                        {
                            continue;
                        }
                        worldObj->playAuxSFX(2001, i + j2, k + l1, i1 + k2, ((Block*)Block::silverfish)->blockID + worldObj->getBlockMetadata(i + j2, k + l1, i1 + k2) * 256);
                        worldObj->setBlockWithNotify(i + j2, k + l1, i1 + k2, 0);
                        Block::silverfish->onBlockDestroyedByPlayer(worldObj, i + j2, k + l1, i1 + k2, 0);
                        if (!rand->nextBoolean())
                        {
                            continue;
                        }
                        flag = true;
                        break;
                    }
                }
            }
        }
    }
    if (entityToAttack == nullptr && !hasPath())
    {
        int j = MathHelper::floor_double(posX);
        int l = MathHelper::floor_double(posY + 0.5);
        int j1 = MathHelper::floor_double(posZ);
        int k1 = rand->nextInt(6);
        int i2 = worldObj->getBlockId(j + Facing::offsetsXForSide[k1], l + Facing::offsetsYForSide[k1], j1 + Facing::offsetsZForSide[k1]);
        if (BlockSilverfish::getPosingIdByMetadata(i2))
        {
            worldObj->setBlockAndMetadataWithNotify(j + Facing::offsetsXForSide[k1], l + Facing::offsetsYForSide[k1], j1 + Facing::offsetsZForSide[k1], ((Block*)Block::silverfish)->blockID, BlockSilverfish::func_35304_f(i2));
            spawnExplosionParticle();
            setEntityDead();
        }
        else
        {
            updateWanderPath();
        }
    }
    else if (entityToAttack != nullptr && !hasPath())
    {
        entityToAttack = nullptr;
    }
}

float EntitySilverfish::getBlockPathWeight(int i, int j, int k)
{
    if (worldObj->getBlockId(i, j - 1, k) == ((Block*)Block::stone)->blockID)
    {
        return 10.0f;
    }
    else
    {
        return EntityMob::getBlockPathWeight(i, j, k);
    }
}

bool EntitySilverfish::func_40147_Y()
{
    return true;
}

bool EntitySilverfish::getCanSpawnHere()
{
    if (EntityMob::getCanSpawnHere())
    {
        EntityPlayer* entityplayer = worldObj->getClosestPlayerToEntity(this, 5.0);
        return entityplayer == nullptr;
    }
    else
    {
        return false;
    }
}

EnumCreatureAttribute EntitySilverfish::getCreatureAttribute() const
{
    return EnumCreatureAttribute::arthropod;
}

} // namespace RevisionEngine

