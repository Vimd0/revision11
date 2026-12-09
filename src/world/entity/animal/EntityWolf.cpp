#include "world/entity/animal/EntityWolf.h"

#include "nbt/NBTTagCompound.h"
#include "world/entity/DamageSource.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/projectile/EntityArrow.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/entity/animal/EntitySheep.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemFood.h"
#include "world/item/ItemStack.h"
#include "world/level/pathfinder/PathEntity.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cctype>
#include <string>
#include <vector>

namespace RevisionEngine
{

namespace
{
bool wolfNamesEqual(const std::string& a, const std::string& b)
{
    if (a.size() != b.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); i++)
    {
        if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
        {
            return false;
        }
    }
    return true;
}
} // namespace

EntityWolf::EntityWolf(World* world) : EntityAnimal(world), looksWithInterest(false), field_25048_b(0.0f), field_25054_c(0.0f), isShaking(false), field_25052_g(false), timeWolfIsShaking(0.0f), prevTimeWolfIsShaking(0.0f)
{
    entityInit();
    texture = "/mob/wolf.png";
    setSize(0.8f, 0.8f);
    moveSpeed = 1.1f;
    setEntityHealth(getMaxHealth());
}

const std::string EntityWolf::getEntityString()
{
    return "Wolf";
}

void EntityWolf::entityInit()
{
    EntityAnimal::entityInit();
    dataWatcher->addObject(16, static_cast<std::int8_t>(0));
    dataWatcher->addObject(17, std::string(""));
    dataWatcher->addObject(18, static_cast<std::int32_t>(getEntityHealth()));
}

int EntityWolf::getMaxHealth()
{
    return !isTamed() ? 8 : 20;
}

bool EntityWolf::canTriggerWalking()
{
    return false;
}

std::string EntityWolf::getEntityTexture()
{
    if (isTamed())
    {
        return "/mob/wolf_tame.png";
    }
    if (isAngry())
    {
        return "/mob/wolf_angry.png";
    }
    else
    {
        return "/mob/wolf.png";
    }
}

void EntityWolf::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityAnimal::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setBoolean("Angry", isAngry());
    nbttagcompound->setBoolean("Sitting", isSitting());
    if (getOwnerName().empty())
    {
        nbttagcompound->setString("Owner", "");
    }
    else
    {
        nbttagcompound->setString("Owner", getOwnerName());
    }
}

void EntityWolf::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityAnimal::readEntityFromNBT(nbttagcompound);
    setAngry(nbttagcompound->getBoolean("Angry"));
    setIsSitting(nbttagcompound->getBoolean("Sitting"));
    std::string s = nbttagcompound->getString("Owner");
    if (s.length() > 0)
    {
        setOwner(s);
        setIsTamed(true);
    }
}

bool EntityWolf::canDespawn()
{
    return isAngry();
}

std::string EntityWolf::getLivingSound()
{
    if (isAngry())
    {
        return "mob.wolf.growl";
    }
    if (rand->nextInt(3) == 0)
    {
        if (isTamed() && dataWatcher->getWatchableObjectInt(18) < 10)
        {
            return "mob.wolf.whine";
        }
        else
        {
            return "mob.wolf.panting";
        }
    }
    else
    {
        return "mob.wolf.bark";
    }
}

std::string EntityWolf::getHurtSound()
{
    return "mob.wolf.hurt";
}

std::string EntityWolf::getDeathSound()
{
    return "mob.wolf.death";
}

float EntityWolf::getSoundVolume()
{
    return 0.4f;
}

int EntityWolf::getDropItemId()
{
    return -1;
}

void EntityWolf::updateEntityActionState()
{
    EntityAnimal::updateEntityActionState();
    if (!hasAttacked && !hasPath() && isTamed() && ridingEntity == nullptr)
    {
        EntityPlayer* entityplayer = nullptr;
        for (std::size_t i = 0; i < worldObj->playerEntities.size(); i++)
        {
            if (wolfNamesEqual(worldObj->playerEntities[i]->username, getOwnerName()))
            {
                entityplayer = worldObj->playerEntities[i];
                break;
            }
        }
        if (entityplayer != nullptr)
        {
            float f = entityplayer->getDistanceToEntity(this);
            if (f > 5.0f)
            {
                getPathOrWalkableBlock(entityplayer, f);
            }
        }
        else if (!isInWater())
        {
            setIsSitting(true);
        }
    }
    else if (entityToAttack == nullptr && !hasPath() && !isTamed() && worldObj->rand->nextInt(100) == 0)
    {
        RevisionEngine::util::AxisAlignedBB* axisalignedbb = RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(posX, posY, posZ, posX + 1.0, posY + 1.0, posZ + 1.0)->expand(16.0, 4.0, 16.0);
        std::vector<Entity*>& list = worldObj->getEntitiesWithinAABB<EntitySheep>(axisalignedbb);
        if (!list.empty())
        {
            setEntityToAttack(list[worldObj->rand->nextInt(static_cast<int>(list.size()))]);
        }
    }
    if (isInWater())
    {
        setIsSitting(false);
    }
    if (!worldObj->multiplayerWorld)
    {
        dataWatcher->updateObject(18, static_cast<std::int32_t>(getEntityHealth()));
    }
}

// Fixes the fleeingTick panic when wolves are angry. Commented out for parity.
/*float EntityWolf::getSpeedModifier()
{
    float f = EntityLiving::getSpeedModifier();
    if (!isAngry() && fleeingTick > 0)
    {
        f *= 2.0f;
    }
    return f;
}*/

void EntityWolf::getPathOrWalkableBlock(Entity* entity, float f)
{
    PathEntity* pathentity = worldObj->getPathToEntity(this, entity, 16.0f);
    if (pathentity == nullptr && f > 12.0f)
    {
        int i = RevisionEngine::util::MathHelper::floor_double(entity->posX) - 2;
        int j = RevisionEngine::util::MathHelper::floor_double(entity->posZ) - 2;
        int k = RevisionEngine::util::MathHelper::floor_double(entity->boundingBox->minY);
        for (int l = 0; l <= 4; l++)
        {
            for (int i1 = 0; i1 <= 4; i1++)
            {
                if ((l < 1 || i1 < 1 || l > 3 || i1 > 3) && worldObj->isBlockNormalCube(i + l, k - 1, j + i1) && !worldObj->isBlockNormalCube(i + l, k, j + i1) && !worldObj->isBlockNormalCube(i + l, k + 1, j + i1))
                {
                    setLocationAndAngles(static_cast<float>(i + l) + 0.5f, k, static_cast<float>(j + i1) + 0.5f, rotationYaw, rotationPitch);
                    return;
                }
            }
        }
    }
    else
    {
        setPathToEntity(pathentity);
    }
}

void EntityWolf::onLivingUpdate()
{
    EntityAnimal::onLivingUpdate();
    looksWithInterest = false;
    if (hasCurrentTarget() && !hasPath() && !isAngry())
    {
        Entity* entity = getCurrentTarget();
        if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
        {
            EntityPlayer* entityplayer = static_cast<EntityPlayer*>(entity);
            ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
            if (itemstack != nullptr)
            {
                if (!isTamed() && itemstack->itemID == Item::bone->shiftedIndex)
                {
                    looksWithInterest = true;
                }
                else if (isTamed() && dynamic_cast<ItemFood*>(Item::itemsList[itemstack->itemID]) != nullptr)
                {
                    looksWithInterest = static_cast<ItemFood*>(Item::itemsList[itemstack->itemID])->getIsWolfsFavoriteMeat();
                }
            }
        }
    }
    if (!worldObj->multiplayerWorld && isShaking && !field_25052_g && !hasPath() && onGround)
    {
        field_25052_g = true;
        timeWolfIsShaking = 0.0f;
        prevTimeWolfIsShaking = 0.0f;
        worldObj->setEntityState(this, static_cast<std::int8_t>(8));
    }
}

void EntityWolf::onUpdate()
{
    EntityAnimal::onUpdate();
    field_25054_c = field_25048_b;
    if (looksWithInterest)
    {
        field_25048_b = field_25048_b + (1.0f - field_25048_b) * 0.4f;
    }
    else
    {
        field_25048_b = field_25048_b + (0.0f - field_25048_b) * 0.4f;
    }
    if (looksWithInterest)
    {
        numTicksToChaseTarget = 10;
    }
    if (isWet())
    {
        isShaking = true;
        field_25052_g = false;
        timeWolfIsShaking = 0.0f;
        prevTimeWolfIsShaking = 0.0f;
    }
    else if ((isShaking || field_25052_g) && field_25052_g)
    {
        if (timeWolfIsShaking == 0.0f)
        {
            worldObj->playSoundAtEntity(this, "mob.wolf.shake", getSoundVolume(), (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f);
        }
        prevTimeWolfIsShaking = timeWolfIsShaking;
        timeWolfIsShaking += 0.05f;
        if (prevTimeWolfIsShaking >= 2.0f)
        {
            isShaking = false;
            field_25052_g = false;
            prevTimeWolfIsShaking = 0.0f;
            timeWolfIsShaking = 0.0f;
        }
        if (timeWolfIsShaking > 0.4f)
        {
            float f = static_cast<float>(boundingBox->minY);
            int i = static_cast<int>(RevisionEngine::util::MathHelper::sin((timeWolfIsShaking - 0.4f) * 3.141593f) * 7.0f);
            for (int j = 0; j < i; j++)
            {
                float f1 = (rand->nextFloat() * 2.0f - 1.0f) * width * 0.5f;
                float f2 = (rand->nextFloat() * 2.0f - 1.0f) * width * 0.5f;
                worldObj->spawnParticle("splash", posX + static_cast<double>(f1), f + 0.8f, posZ + static_cast<double>(f2), motionX, motionY, motionZ);
            }
        }
    }
}

bool EntityWolf::getWolfShaking() const
{
    return isShaking;
}

float EntityWolf::getShadingWhileShaking(float f) const
{
    return 0.75f + ((prevTimeWolfIsShaking + (timeWolfIsShaking - prevTimeWolfIsShaking) * f) / 2.0f) * 0.25f;
}

float EntityWolf::getShakeAngle(float f, float f1) const
{
    float f2 = (prevTimeWolfIsShaking + (timeWolfIsShaking - prevTimeWolfIsShaking) * f + f1) / 1.8f;
    if (f2 < 0.0f)
    {
        f2 = 0.0f;
    }
    else if (f2 > 1.0f)
    {
        f2 = 1.0f;
    }
    return RevisionEngine::util::MathHelper::sin(f2 * 3.141593f) * RevisionEngine::util::MathHelper::sin(f2 * 3.141593f * 11.0f) * 0.15f * 3.141593f;
}

float EntityWolf::getInterestedAngle(float f) const
{
    return (field_25054_c + (field_25048_b - field_25054_c) * f) * 0.15f * 3.141593f;
}

float EntityWolf::getEyeHeight()
{
    return height * 0.8f;
}

int EntityWolf::getVerticalFaceSpeed()
{
    if (isSitting())
    {
        return 20;
    }
    else
    {
        return EntityAnimal::getVerticalFaceSpeed();
    }
}

bool EntityWolf::isMovementCeased()
{
    return isSitting() || field_25052_g;
}

bool EntityWolf::attackEntityFrom(DamageSource* damagesource, int i)
{
    Entity* entity = damagesource->getEntity();
    setIsSitting(false);
    if (entity != nullptr && dynamic_cast<EntityPlayer*>(entity) == nullptr && dynamic_cast<EntityArrow*>(entity) == nullptr)
    {
        i = (i + 1) / 2;
    }
    if (EntityAnimal::attackEntityFrom(damagesource, i))
    {
        if (!isTamed() && !isAngry())
        {
            if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
            {
                setAngry(true);
                entityToAttack = entity;
            }
            if (dynamic_cast<EntityArrow*>(entity) != nullptr && static_cast<EntityArrow*>(entity)->getShootingEntity() != nullptr)
            {
                entity = static_cast<EntityArrow*>(entity)->getShootingEntity();
            }
            if (dynamic_cast<EntityLiving*>(entity) != nullptr)
            {
                RevisionEngine::util::AxisAlignedBB* axisalignedbb = RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(posX, posY, posZ, posX + 1.0, posY + 1.0, posZ + 1.0)->expand(16.0, 4.0, 16.0);
                std::vector<Entity*>& list = worldObj->getEntitiesWithinAABB<EntityWolf>(axisalignedbb);
                for (std::size_t l = 0; l < list.size(); l++)
                {
                    Entity* entity1 = list[l];
                    EntityWolf* entitywolf = static_cast<EntityWolf*>(entity1);
                    if (!entitywolf->isTamed() && entitywolf->entityToAttack == nullptr)
                    {
                        entitywolf->entityToAttack = entity;
                        if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
                        {
                            entitywolf->setAngry(true);
                        }
                    }
                }
            }
        }
        else if (entity != this && entity != nullptr)
        {
            if (isTamed() && dynamic_cast<EntityPlayer*>(entity) != nullptr && wolfNamesEqual(static_cast<EntityPlayer*>(entity)->username, getOwnerName()))
            {
                return true;
            }
            entityToAttack = entity;
        }
        return true;
    }
    else
    {
        return false;
    }
}

Entity* EntityWolf::findPlayerToAttack()
{
    if (isAngry())
    {
        return worldObj->getClosestPlayerToEntity(this, 16.0);
    }
    // Java 1.1 returns null here.
    if (isTamed() && getInLove() > 0)
    {
        return EntityAnimal::findPlayerToAttack();
    }
    return nullptr;
}

void EntityWolf::setEntityToAttack(Entity* entity)
{
    EntityAnimal::setEntityToAttack(entity);
    // Java 1.5.2 EntityWolf.setAttackTarget: acquiring a player target is what
    // marks the wolf angry. Without this the angry flag is only ever set from
    // EntityWolf::attackEntityFrom, so a wolf that locks onto a player drops the
    // chase as soon as findPlayerToAttack stops volunteering a target.
    if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
    {
        setAngry(true);
    }
}

void EntityWolf::attackEntity(Entity* entity, float f)
{
    // Java 1.1 EntityWolf:406 does not chain to EntityAnimal::attackEntity,
    // so the inLove procreate path in EntityAnimal.cpp never ran.
    const bool wasInLove = getInLove() > 0;
    Entity* chaseTarget = entityToAttack;
    EntityAnimal::attackEntity(entity, f);
    if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
    {
        hasAttacked = isMovementCeased();
    }
    if (wasInLove || getInLove() > 0)
    {
        return;
    }
    entityToAttack = chaseTarget;
    // Java 1.1 EntityWolf sets attackTime without ever testing it,
    // so a wolf attacks once per tick rather than once per second.
    if (f > 2.0f && f < 6.0f && rand->nextInt(10) == 0 && onGround)
    {
        double d = entity->posX - posX;
        double d1 = entity->posZ - posZ;
        float f1 = RevisionEngine::util::MathHelper::sqrt_double(d * d + d1 * d1);
        motionX = (d / static_cast<double>(f1)) * 0.5 * 0.80000001192092896 + motionX * 0.20000000298023224;
        motionZ = (d1 / static_cast<double>(f1)) * 0.5 * 0.80000001192092896 + motionZ * 0.20000000298023224;
        motionY = 0.40000000596046448;
    }
    if (f < 1.5f && entity->boundingBox->maxY > boundingBox->minY && entity->boundingBox->minY < boundingBox->maxY)
    {
        attackTime = 20;
        int byte0 = 2;
        if (isTamed())
        {
            byte0 = 4;
        }
        entity->attackEntityFrom(DamageSource::causeMobDamage(this), byte0);
    }
}

bool EntityWolf::interact(EntityPlayer* entityplayer)
{
    ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
    if (!isTamed())
    {
        if (itemstack != nullptr && itemstack->itemID == Item::bone->shiftedIndex && !isAngry())
        {
            if (!entityplayer->capabilities->depleteBuckets)
            {
                itemstack->stackSize--;
            }
            if (itemstack->stackSize <= 0)
            {
                entityplayer->inventory->setInventorySlotContents(entityplayer->inventory->currentItem, nullptr);
            }
            if (!worldObj->multiplayerWorld)
            {
                if (rand->nextInt(3) == 0)
                {
                    setIsTamed(true);
                    setPathToEntity(nullptr);
                    setIsSitting(true);
                    setEntityHealth(20);
                    setOwner(entityplayer->username);
                    showHeartsOrSmokeFX(true);
                    worldObj->setEntityState(this, static_cast<std::int8_t>(7));
                }
                else
                {
                    showHeartsOrSmokeFX(false);
                    worldObj->setEntityState(this, static_cast<std::int8_t>(6));
                }
            }
            return true;
        }
    }
    else
    {
        if (itemstack != nullptr && dynamic_cast<ItemFood*>(Item::itemsList[itemstack->itemID]) != nullptr)
        {
            ItemFood* itemfood = static_cast<ItemFood*>(Item::itemsList[itemstack->itemID]);
            if (itemfood->getIsWolfsFavoriteMeat() && dataWatcher->getWatchableObjectInt(18) < 20)
            {
                if (!entityplayer->capabilities->depleteBuckets)
                {
                    itemstack->stackSize--;
                }
                heal(itemfood->getHealAmount());
                if (itemstack->stackSize <= 0)
                {
                    entityplayer->inventory->setInventorySlotContents(entityplayer->inventory->currentItem, nullptr);
                }
                return true;
            }
        }
        if (wolfNamesEqual(entityplayer->username, getOwnerName()) && !isWheat(itemstack))
        {
            if (!worldObj->multiplayerWorld)
            {
                setIsSitting(!isSitting());
                isJumping = false;
                setPathToEntity(nullptr);
            }
            return true;
        }
    }
    return EntityAnimal::interact(entityplayer);
}

bool EntityWolf::isWheat(ItemStack* itemstack)
{
    // Java 1.1 keeps EntityWolf off EntityAnimal entirely, so a wolf is fed meat and never wheat.
    if (!isTamed() || itemstack == nullptr)
    {
        return false;
    }
    ItemFood* itemfood = dynamic_cast<ItemFood*>(Item::itemsList[itemstack->itemID]);
    return itemfood != nullptr && itemfood->getIsWolfsFavoriteMeat();
}

void EntityWolf::showHeartsOrSmokeFX(bool flag)
{
    std::string s = "heart";
    if (!flag)
    {
        s = "smoke";
    }
    for (int i = 0; i < 7; i++)
    {
        double d = rand->nextGaussian() * 0.02;
        double d1 = rand->nextGaussian() * 0.02;
        double d2 = rand->nextGaussian() * 0.02;
        worldObj->spawnParticle(s, (posX + static_cast<double>(rand->nextFloat() * width * 2.0f)) - static_cast<double>(width), posY + 0.5 + static_cast<double>(rand->nextFloat() * height), (posZ + static_cast<double>(rand->nextFloat() * width * 2.0f)) - static_cast<double>(width), d, d1, d2);
    }
}

void EntityWolf::handleHealthUpdate(std::int8_t byte0)
{
    if (byte0 == 7)
    {
        showHeartsOrSmokeFX(true);
    }
    else if (byte0 == 6)
    {
        showHeartsOrSmokeFX(false);
    }
    else if (byte0 == 8)
    {
        field_25052_g = true;
        timeWolfIsShaking = 0.0f;
        prevTimeWolfIsShaking = 0.0f;
    }
    else
    {
        EntityAnimal::handleHealthUpdate(byte0);
    }
}

float EntityWolf::setTailRotation()
{
    if (isAngry())
    {
        return 1.53938f;
    }
    if (isTamed())
    {
        return (0.55f - static_cast<float>(20 - dataWatcher->getWatchableObjectInt(18)) * 0.02f) * 3.141593f;
    }
    else
    {
        return 0.6283185f;
    }
}

int EntityWolf::getMaxSpawnedInChunk()
{
    return 8;
}

std::string EntityWolf::getOwnerName()
{
    return dataWatcher->getWatchableObjectString(17);
}

void EntityWolf::setOwner(const std::string& s)
{
    dataWatcher->updateObject(17, s);
}

bool EntityWolf::isSitting()
{
    return (dataWatcher->getWatchableObjectByte(16) & 1) != 0;
}

void EntityWolf::setIsSitting(bool flag)
{
    std::int8_t byte0 = dataWatcher->getWatchableObjectByte(16);
    if (flag)
    {
        dataWatcher->updateObject(16, static_cast<std::int8_t>(byte0 | 1));
    }
    else
    {
        dataWatcher->updateObject(16, static_cast<std::int8_t>(byte0 & -2));
    }
}

bool EntityWolf::isAngry()
{
    return (dataWatcher->getWatchableObjectByte(16) & 2) != 0;
}

void EntityWolf::setAngry(bool flag)
{
    std::int8_t byte0 = dataWatcher->getWatchableObjectByte(16);
    if (flag)
    {
        dataWatcher->updateObject(16, static_cast<std::int8_t>(byte0 | 2));
    }
    else
    {
        dataWatcher->updateObject(16, static_cast<std::int8_t>(byte0 & -3));
    }
}

bool EntityWolf::isTamed()
{
    return (dataWatcher->getWatchableObjectByte(16) & 4) != 0;
}

void EntityWolf::setIsTamed(bool flag)
{
    std::int8_t byte0 = dataWatcher->getWatchableObjectByte(16);
    if (flag)
    {
        dataWatcher->updateObject(16, static_cast<std::int8_t>(byte0 | 4));
    }
    else
    {
        dataWatcher->updateObject(16, static_cast<std::int8_t>(byte0 & -5));
    }
}

EntityAnimal* EntityWolf::spawnBabyAnimal(EntityAnimal* mate)
{
    (void)mate;
    // Absent in java 1.1
    EntityWolf* pup = new EntityWolf(worldObj);
    const std::string owner = getOwnerName();
    if (!owner.empty())
    {
        pup->setOwner(owner);
        pup->setIsTamed(true);
        pup->setEntityHealth(pup->getMaxHealth());
    }
    return pup;
}

} // namespace RevisionEngine

