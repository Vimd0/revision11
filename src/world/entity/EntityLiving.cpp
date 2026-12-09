#include "world/entity/EntityLiving.h"

#include "world/level/block/Block.h"
#include "client/Minecraft.h"
#include "util/EnvironmentMode.h"
#include "client/GameSettings.h"
#include "world/entity/CombatEntry.h"
#include "world/entity/CombatTracker.h"
#include "world/entity/DamageSource.h"
#include "locale/StatCollector.h"
#include "world/entity/DataWatcher.h"
#include "world/item/enchantment/EnchantmentHelper.h"
#include "world/entity/Entity.h"
#include "world/entity/ai/EntityAITasks.h"
#include "world/entity/ai/EntityJumpHelper.h"
#include "world/entity/ai/EntityLookHelper.h"
#include "world/entity/ai/EntityMoveHelper.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/entity/animal/EntityWolf.h"
#include "world/entity/EntityXPOrb.h"
#include "world/entity/EnumCreatureAttribute.h"
#include "world/level/pathfinder/INavigate.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/pathfinder/PathNavigate.h"
#include "world/item/potion/Potion.h"
#include "world/item/potion/PotionEffect.h"
#include "world/item/potion/PotionHelper.h"
#include "world/level/block/StepSound.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"
#include "util/Profiler.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

#include <cmath>
#include <string>
#include <vector>

namespace RevisionEngine
{

using RevisionEngine::util::Profiler;

EntityLiving::EntityLiving(World* world) : Entity(world)
{
    heartsHalvesLife = 20;
    field_9365_p = 0.0f;
    field_9363_r = 0.0f;
    renderYawOffset = 0.0f;
    prevRenderYawOffset = 0.0f;
    field_46015_bf = 0.0f;
    field_46016_bg = 0.0f;
    field_9362_u = 0.0f;
    field_9361_v = 0.0f;
    field_9360_w = 0.0f;
    field_9359_x = 0.0f;
    field_9358_y = true;
    texture = "/mob/char.png";
    field_9355_A = true;
    field_9353_B = 0.0f;
    entityType = "";
    field_9349_D = 1.0f;
    scoreValue = 0;
    field_9345_F = 0.0f;
    landMovementFactor = 0.1f;
    jumpMovementFactor = 0.02f;
    prevSwingProgress = 0.0f;
    swingProgress = 0.0f;
    swinging = false;
    swingTime = 0;
    health = 0;
    prevHealth = 0;
    carryoverDamage = 0;
    livingSoundTime = 0;
    hurtTime = 0;
    maxHurtTime = 0;
    hurtResistantTime = 0;
    hurtResistantTimePrev = 0;
    attackedAtYaw = 0.0f;
    deathTime = 0;
    attackTime = 0;
    prevCameraPitch = 0.0f;
    cameraPitch = 0.0f;
    unused_flag = false;
    experienceValue = 0;
    field_9326_T = -1;
    field_9325_U = static_cast<float>(rand->nextDouble() * 0.89999997615814209 + 0.10000000149011612);
    field_705_Q = 0.0f;
    field_704_R = 0.0f;
    field_703_S = 0.0f;
    attackingPlayer = nullptr;
    recentlyHit = 0;
    combatTracker = new CombatTracker(this);
    entityLivingToAttack = nullptr;
    revengeTargetTime = 0;
    field_46020_bQ = nullptr;
    arrowHitTempCounter = 0;
    arrowHitTimer = 0;
    field_39001_b = true;
    field_39002_c = 0;
    newPosRotationIncrements = 0;
    newPosX = 0.0;
    newPosY = 0.0;
    newPosZ = 0.0;
    newRotationYaw = 0.0;
    newRotationPitch = 0.0;
    field_9348_ae = 0.0f;
    naturalArmorRating = 0;
    entityAge = 0;
    moveStrafing = 0.0f;
    moveForward = 0.0f;
    randomYawVelocity = 0.0f;
    isJumping = false;
    defaultPitch = 0.0f;
    moveSpeed = 0.7f;
    field_39003_d = 0;
    currentTarget = nullptr;
    numTicksToChaseTarget = 0;
    preventEntitySpawning = true;
    field_46019_bU = new EntityAITasks();
    field_9363_r = static_cast<float>(rand->nextDouble() + 1.0) * 0.01f;
    setPosition(posX, posY, posZ);
    field_9365_p = static_cast<float>(rand->nextDouble()) * 12398.0f;
    rotationYaw = static_cast<float>(rand->nextDouble() * 3.1415927410125732 * 2.0);
    rotationPitch = 0.0f;
    prevRotationPitch = 0.0f;
    field_46015_bf = rotationYaw;
    stepHeight = 0.5f;
    field_46017_d = new EntityLookHelper(this);
    field_46018_e = new EntityMoveHelper(this, moveSpeed);
    field_46021_am = new EntityJumpHelper(this);
    field_46022_an = new PathNavigate(this, world);
}

EntityLiving::~EntityLiving()
{
    delete field_46019_bU;
    delete field_46022_an;
    delete field_46018_e;
    delete field_46017_d;
    delete field_46021_am;
    delete combatTracker;
}

RevisionEngine::util::Random* EntityLiving::func_46004_aK()
{
    return rand;
}

EntityLiving* EntityLiving::func_46007_aL()
{
    return field_46020_bQ;
}

int EntityLiving::func_46011_aM()
{
    return entityAge;
}

EntityLookHelper* EntityLiving::func_46008_aG()
{
    return field_46017_d;
}

EntityMoveHelper* EntityLiving::func_46009_aH()
{
    return field_46018_e;
}

EntityJumpHelper* EntityLiving::func_46005_aI()
{
    return field_46021_am;
}

INavigate* EntityLiving::func_46012_aJ()
{
    return field_46022_an;
}

void EntityLiving::entityInit()
{
    dataWatcher->addObject(8, static_cast<std::int32_t>(field_39002_c));
}

bool EntityLiving::canEntityBeSeen(Entity* entity)
{
    return worldObj->rayTraceBlocks(RevisionEngine::util::Vec3D::createVector(posX, posY + (double)getEyeHeight(), posZ), RevisionEngine::util::Vec3D::createVector(entity->posX, entity->posY + (double)entity->getEyeHeight(), entity->posZ)) == nullptr;
}

std::string EntityLiving::getEntityTexture()
{
    return texture;
}

bool EntityLiving::canBeCollidedWith()
{
    return !isDead;
}

bool EntityLiving::canBePushed()
{
    return !isDead;
}

float EntityLiving::getEyeHeight()
{
    return height * 0.85f;
}

int EntityLiving::getTalkInterval()
{
    return 80;
}

void EntityLiving::playLivingSound()
{
    std::string s = getLivingSound();
    if (!s.empty())
    {
        worldObj->playSoundAtEntity(this, s, getSoundVolume(), getSoundPitch());
    }
}

void EntityLiving::onEntityUpdate()
{
    prevSwingProgress = swingProgress;
    // Java's player swing is six ticks (reduced by Haste); Beta and Pocket's
    // humanoid swing is eight. Non-player humanoids follow the active
    // pipeline's player speed so their attack animation matches the world.
    if (!isPlayer())
    {
        const int swingDuration = util::EnvironmentMode::usesLegacyLighting() ? 8 : 6;
        if (swinging)
        {
            if (++swingTime >= swingDuration)
            {
                swingTime = 0;
                swinging = false;
            }
        }
        else
        {
            swingTime = 0;
        }
        swingProgress = static_cast<float>(swingTime) / static_cast<float>(swingDuration);
    }
    Entity::onEntityUpdate();
    Profiler::startSection("mobBaseTick");
    if (rand->nextInt(1000) < livingSoundTime++)
    {
        livingSoundTime = -getTalkInterval();
        playLivingSound();
    }
    if (isEntityAlive() && isEntityInsideOpaqueBlock())
    {
        // Java: `if (!attackEntityFrom(DamageSource.inWall, 1));` - the result
        // is discarded; only the call's side effects matter.
        attackEntityFrom(DamageSource::inWall, 1);
    }
    if (isImmuneToFire() || worldObj->multiplayerWorld)
    {
        extinguish();
    }
    if (isEntityAlive() && isInsideOfMaterial(Material::water) && !canBreatheUnderwater() && activePotionsMap.find(Potion::waterBreathing->id) == activePotionsMap.end())
    {
        setAir(decreaseAirSupply(getAir()));
        if (getAir() == -20)
        {
            setAir(0);
            for (int i = 0; i < 8; i++)
            {
                float f = rand->nextFloat() - rand->nextFloat();
                float f1 = rand->nextFloat() - rand->nextFloat();
                float f2 = rand->nextFloat() - rand->nextFloat();
                worldObj->spawnParticle("bubble", posX + (double)f, posY + (double)f1, posZ + (double)f2, motionX, motionY, motionZ);
            }
            attackEntityFrom(DamageSource::drown, 2);
        }
        extinguish();
    }
    else
    {
        // A player that surfaces after exhausting all air refills with a breath.
        if (getAir() <= 0 && isPlayer())
        {
            worldObj->playSoundAtEntity(this, "random.breath", 1.0f, (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f);
        }
        setAir(300);
    }
    prevCameraPitch = cameraPitch;
    if (attackTime > 0)
    {
        attackTime--;
    }
    if (hurtTime > 0)
    {
        hurtTime--;
    }
    if (heartsLife > 0)
    {
        heartsLife--;
    }
    if (health <= 0)
    {
        onDeathUpdate();
    }
    if (recentlyHit > 0)
    {
        recentlyHit--;
    }
    else
    {
        attackingPlayer = nullptr;
    }
    updatePotionEffects();
    field_9359_x = field_9360_w;
    prevRenderYawOffset = renderYawOffset;
    field_46016_bg = field_46015_bf;
    prevRotationYaw = rotationYaw;
    prevRotationPitch = rotationPitch;
    Profiler::endSection();
}

void EntityLiving::onDeathUpdate()
{
    deathTime++;
    if (deathTime == 20)
    {
        if (!worldObj->multiplayerWorld && !BetaContent::isBetaWorld(worldObj) && !PocketContent::isPocketWorld(worldObj) && (recentlyHit > 0 || isPlayer()) && !isChild())
        {
            int i = getExperiencePoints(attackingPlayer);
            while (i > 0)
            {
                int j = EntityXPOrb::getXPSplit(i);
                i -= j;
                worldObj->spawnEntityInWorld(new EntityXPOrb(worldObj, posX, posY, posZ, j));
            }
        }
        onEntityDeath();
        setEntityDead();
        for (int j = 0; j < 20; j++)
        {
            double d = rand->nextGaussian() * 0.02;
            double d1 = rand->nextGaussian() * 0.02;
            double d2 = rand->nextGaussian() * 0.02;
            worldObj->spawnParticle("explode", (posX + (double)(rand->nextFloat() * width * 2.0f)) - (double)width, posY + (double)(rand->nextFloat() * height), (posZ + (double)(rand->nextFloat() * width * 2.0f)) - (double)width, d, d1, d2);
        }
    }
}

int EntityLiving::decreaseAirSupply(int i)
{
    return i - 1;
}

int EntityLiving::getExperiencePoints(EntityPlayer* entityplayer)
{
    (void)entityplayer;
    return experienceValue;
}

bool EntityLiving::isPlayer()
{
    return false;
}

void EntityLiving::spawnExplosionParticle()
{
    for (int i = 0; i < 20; i++)
    {
        double d = rand->nextGaussian() * 0.02;
        double d1 = rand->nextGaussian() * 0.02;
        double d2 = rand->nextGaussian() * 0.02;
        double d3 = 10.0;
        worldObj->spawnParticle("explode", (posX + (double)(rand->nextFloat() * width * 2.0f)) - (double)width - d * d3, (posY + (double)(rand->nextFloat() * height)) - d1 * d3, (posZ + (double)(rand->nextFloat() * width * 2.0f)) - (double)width - d2 * d3, d, d1, d2);
    }
}

void EntityLiving::updateRidden()
{
    Entity::updateRidden();
    field_9362_u = field_9361_v;
    field_9361_v = 0.0f;
    fallDistance = 0.0f;
}

void EntityLiving::setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i)
{
    yOffset = 0.0f;
    newPosX = d;
    newPosY = d1;
    newPosZ = d2;
    newRotationYaw = f;
    newRotationPitch = f1;
    newPosRotationIncrements = i;
}

void EntityLiving::onUpdate()
{
    Entity::onUpdate();
    // Java 1.5.2: refresh the tracker's fall location every tick.
    combatTracker->updateFallLocation();
    if (entityLivingToAttack != nullptr)
    {
        entityLivingToAttack = nullptr;
    }
    else if (revengeTargetTime > 0)
    {
        revengeTargetTime--;
    }
    if (arrowHitTempCounter > 0)
    {
        if (arrowHitTimer <= 0)
        {
            arrowHitTimer = 60;
        }
        arrowHitTimer--;
        if (arrowHitTimer <= 0)
        {
            arrowHitTempCounter--;
        }
    }
    onLivingUpdate();
    double d = posX - prevPosX;
    double d1 = posZ - prevPosZ;
    float f = RevisionEngine::util::MathHelper::sqrt_double(d * d + d1 * d1);
    float f1 = renderYawOffset;
    float f2 = 0.0f;
    field_9362_u = field_9361_v;
    float f3 = 0.0f;
    if (f > 0.05f)
    {
        f3 = 1.0f;
        f2 = f * 3.0f;
        f1 = static_cast<float>((RevisionEngine::util::MathHelper::atan2(d1, d) * 180.0) / 3.1415926535897931) - 90.0f;
    }
    // Snapping the rendered body yaw to the look yaw during a swing is the
    // global body adjustment of the attack animation. Players always keep it;
    // the Monster Attack Animation option gates it for every other entity.
    if (swingProgress > 0.0f && (isPlayer() || util::EnvironmentMode::monsterAttackAnimationEnabled()))
    {
        f1 = rotationYaw;
    }
    if (!onGround)
    {
        f3 = 0.0f;
    }
    field_9361_v = field_9361_v + (f3 - field_9361_v) * 0.3f;
    float f4;
    for (f4 = f1 - renderYawOffset; f4 < -180.0f; f4 += 360.0f)
    {
    }
    for (; f4 >= 180.0f; f4 -= 360.0f)
    {
    }
    renderYawOffset += f4 * 0.3f;
    float f5;
    for (f5 = rotationYaw - renderYawOffset; f5 < -180.0f; f5 += 360.0f)
    {
    }
    for (; f5 >= 180.0f; f5 -= 360.0f)
    {
    }
    bool flag = f5 < -90.0f || f5 >= 90.0f;
    if (f5 < -75.0f)
    {
        f5 = -75.0f;
    }
    if (f5 >= 75.0f)
    {
        f5 = 75.0f;
    }
    renderYawOffset = rotationYaw - f5;
    if (f5 * f5 > 2500.0f)
    {
        renderYawOffset += f5 * 0.2f;
    }
    if (flag)
    {
        f2 *= -1.0f;
    }
    for (; rotationYaw - prevRotationYaw < -180.0f; prevRotationYaw -= 360.0f)
    {
    }
    for (; rotationYaw - prevRotationYaw >= 180.0f; prevRotationYaw += 360.0f)
    {
    }
    for (; renderYawOffset - prevRenderYawOffset < -180.0f; prevRenderYawOffset -= 360.0f)
    {
    }
    for (; renderYawOffset - prevRenderYawOffset >= 180.0f; prevRenderYawOffset += 360.0f)
    {
    }
    for (; rotationPitch - prevRotationPitch < -180.0f; prevRotationPitch -= 360.0f)
    {
    }
    for (; rotationPitch - prevRotationPitch >= 180.0f; prevRotationPitch += 360.0f)
    {
    }
    field_9360_w += f2;
}

void EntityLiving::setSize(float f, float f1)
{
    Entity::setSize(f, f1);
}

void EntityLiving::heal(int i)
{
    if (health <= 0)
    {
        return;
    }
    health += i;
    if (health > getMaxHealth())
    {
        health = getMaxHealth();
    }
    // Beta's food heal sets half the counter.
    heartsLife = heartsHalvesLife / 2;
    if (worldObj != nullptr && worldObj->usesLegacyFeatureRules())
    {
        heartsLife++;
    }
}

int EntityLiving::getEntityHealth()
{
    return health;
}

void EntityLiving::setEntityHealth(int i)
{
    health = i;
    // Java quirk preserved verbatim: the clamped value is assigned back to the parameter, not to health.
    if (i > getMaxHealth())
    {
        i = getMaxHealth();
    }
}

bool EntityLiving::attackEntityFrom(DamageSource* damagesource, int i)
{
    if (worldObj->multiplayerWorld)
    {
        return false;
    }
    entityAge = 0;
    if (health <= 0)
    {
        return false;
    }
    if (damagesource->fireDamage() && isPotionActive(Potion::fireResistance))
    {
        return false;
    }
    field_704_R = 1.5f;
    bool flag = true;
    if ((float)heartsLife > (float)heartsHalvesLife / 2.0f)
    {
        if (i <= naturalArmorRating)
        {
            return false;
        }
        damageEntity(damagesource, i - naturalArmorRating);
        naturalArmorRating = i;
        flag = false;
    }
    else
    {
        naturalArmorRating = i;
        prevHealth = health;
        heartsLife = heartsHalvesLife;
        damageEntity(damagesource, i);
        hurtTime = maxHurtTime = 10;
    }
    attackedAtYaw = 0.0f;
    Entity* entity = damagesource->getEntity();
    if (entity != nullptr)
    {
        if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
        {
            recentlyHit = 60;
            attackingPlayer = static_cast<EntityPlayer*>(entity);
        }
        else
        {
            EntityWolf* entitywolf = dynamic_cast<EntityWolf*>(entity);
            if (entitywolf != nullptr && entitywolf->isTamed())
            {
                recentlyHit = 60;
                attackingPlayer = nullptr;
            }
        }
    }
    if (flag)
    {
        worldObj->setEntityState(this, static_cast<std::int8_t>(2));
        setBeenAttacked();
        if (entity != nullptr)
        {
            double d = entity->posX - posX;
            double d1;
            for (d1 = entity->posZ - posZ; d * d + d1 * d1 < 0.0001; d1 = (rand->nextDouble() - rand->nextDouble()) * 0.01)
            {
                d = (rand->nextDouble() - rand->nextDouble()) * 0.01;
            }
            attackedAtYaw = static_cast<float>((RevisionEngine::util::MathHelper::atan2(d1, d) * 180.0) / 3.1415926535897931) - rotationYaw;
            knockBack(entity, i, d, d1);
        }
        else
        {
            attackedAtYaw = static_cast<float>(static_cast<int>(rand->nextDouble() * 2.0) * 180);
        }
    }
    if (health <= 0)
    {
        if (flag)
        {
            worldObj->playSoundAtEntity(this, getDeathSound(), getSoundVolume(), getSoundPitch());
        }
        onDeath(damagesource);
    }
    else if (flag)
    {
        worldObj->playSoundAtEntity(this, getHurtSound(), getSoundVolume(), getSoundPitch());
    }
    return true;
}

float EntityLiving::getSoundPitch()
{
    if (isChild())
    {
        return (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.5f;
    }
    else
    {
        return (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f;
    }
}

void EntityLiving::performHurtAnimation()
{
    hurtTime = maxHurtTime = 10;
    attackedAtYaw = 0.0f;
}

int EntityLiving::getTotalArmorValue()
{
    return 0;
}

void EntityLiving::func_40125_g(int i)
{
    (void)i;
}

int EntityLiving::applyArmorCalculations(DamageSource* damagesource, int i)
{
    if (!damagesource->isUnblockable())
    {
        int j = 25 - getTotalArmorValue();
        int k = i * j + carryoverDamage;
        func_40125_g(i);
        i = k / 25;
        carryoverDamage = k % 25;
    }
    return i;
}

int EntityLiving::applyPotionDamageCalculations(DamageSource* damagesource, int i)
{
    (void)damagesource;
    if (isPotionActive(Potion::resistance))
    {
        int j = (getActivePotionEffect(Potion::resistance)->getAmplifier() + 1) * 5;
        int k = 25 - j;
        int l = i * k + carryoverDamage;
        i = l / 25;
        carryoverDamage = l % 25;
    }
    return i;
}

void EntityLiving::damageEntity(DamageSource* damagesource, int i)
{
    i = applyArmorCalculations(damagesource, i);
    i = applyPotionDamageCalculations(damagesource, i);
    int j = health;
    health -= i;
    // Java 1.5.2: every applied hit is recorded in the combat tracker.
    combatTracker->recordDamage(damagesource, j, i);
}

float EntityLiving::getSoundVolume()
{
    return 1.0f;
}

std::string EntityLiving::getLivingSound()
{
    return "";
}

std::string EntityLiving::getHurtSound()
{
    if (client::Minecraft::theMinecraft != nullptr && client::Minecraft::theMinecraft->gameSettings != nullptr && !client::Minecraft::theMinecraft->gameSettings->hurtSound)
    {
        return "random.hurt";
    }
    return "damage.hurtflesh";
}

std::string EntityLiving::getDeathSound()
{
    if (client::Minecraft::theMinecraft != nullptr && client::Minecraft::theMinecraft->gameSettings != nullptr && !client::Minecraft::theMinecraft->gameSettings->hurtSound)
    {
        return "random.hurt";
    }
    return "damage.hurtflesh";
}

void EntityLiving::knockBack(Entity* entity, int i, double d, double d1)
{
    (void)entity;
    (void)i;
    isAirBorne = true;
    float f = RevisionEngine::util::MathHelper::sqrt_double(d * d + d1 * d1);
    float f1 = 0.4f;
    motionX /= 2.0;
    motionY /= 2.0;
    motionZ /= 2.0;
    motionX -= (d / (double)f) * (double)f1;
    motionY += f1;
    motionZ -= (d1 / (double)f) * (double)f1;
    if (motionY > 0.40000000596046448)
    {
        motionY = 0.40000000596046448;
    }
}

std::string EntityLiving::getTranslatedEntityName()
{
    const std::string& entityString = getEntityString();
    if (entityString.empty())
    {
        return "generic";
    }
    std::string key = "entity." + entityString + ".name";
    std::string translated = StatCollector::translateToLocal(key);
    // Java StatCollector.translateToLocal returns the key itself when missing.
    return translated == key ? entityString : translated;
}

EntityLiving* EntityLiving::getAttackingEntity()
{
    if (combatTracker->getBestAttacker() != nullptr)
    {
        return combatTracker->getBestAttacker();
    }
    if (attackingPlayer != nullptr)
    {
        return attackingPlayer;
    }
    return entityLivingToAttack;
}

void EntityLiving::onDeath(DamageSource* damagesource)
{
    Entity* entity = damagesource->getEntity();
    EntityLiving* entityliving = getAttackingEntity();
    if (scoreValue >= 0 && entityliving != nullptr)
    {
        entityliving->addToPlayerScore(this, scoreValue);
    }
    if (entity != nullptr)
    {
        entity->onKillEntity(this);
    }
    unused_flag = true;
    if (!worldObj->multiplayerWorld)
    {
        int i = 0;
        if (dynamic_cast<EntityPlayer*>(entity) != nullptr)
        {
            i = EnchantmentHelper::getLootingModifier(static_cast<EntityPlayer*>(entity)->inventory);
        }
        // Suppresses loot for babies;
        if (!isChild())
        {
            dropFewItems(recentlyHit > 0, i);
        }
    }
    worldObj->setEntityState(this, static_cast<std::int8_t>(3));
}

void EntityLiving::dropFewItems(bool flag, int i)
{
    (void)flag;
    int j = getDropItemId();
    if (j > 0)
    {
        int k = rand->nextInt(3);
        if (!BetaContent::isBetaWorld(worldObj) && !PocketContent::isPocketWorld(worldObj) && i > 0)
        {
            k += rand->nextInt(i + 1);
        }
        for (int l = 0; l < k; l++)
        {
            dropItem(j, 1);
        }
    }
}

int EntityLiving::getDropItemId()
{
    return 0;
}

void EntityLiving::fall(float f)
{
    Entity::fall(f);
    // Java 1.5.2: refresh the fall location before fall damage is recorded.
    combatTracker->updateFallLocation();
    int i = static_cast<int>(std::ceil(f - 3.0f));
    if (i > 0)
    {
        if (i > 4)
        {
            worldObj->playSoundAtEntity(this, "damage.fallbig", 1.0f, 1.0f);
        }
        else
        {
            worldObj->playSoundAtEntity(this, "damage.fallsmall", 1.0f, 1.0f);
        }
        attackEntityFrom(DamageSource::fall, i);
        int j = worldObj->getBlockId(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(posY - 0.20000000298023224 - (double)yOffset), RevisionEngine::util::MathHelper::floor_double(posZ));
        if (j > 0)
        {
            StepSound* stepsound = Block::blocksList[j]->stepSound;
            worldObj->playSoundAtEntity(this, stepsound->stepSoundDir2(), stepsound->getVolume() * 0.5f, stepsound->getPitch() * 0.75f);
        }
    }
}

void EntityLiving::moveEntityWithHeading(float f, float f1)
{
    bool flyingPlayer = false;
    if (EntityPlayer* player = dynamic_cast<EntityPlayer*>(this))
    {
        flyingPlayer = player->capabilities != nullptr && player->capabilities->isFlying;
    }
    if (isInWater() && !flyingPlayer)
    {
        double d = posY;
        moveFlying(f, f1, 0.02f);
        moveEntity(motionX, motionY, motionZ);
        motionX *= 0.80000001192092896;
        motionY *= 0.80000001192092896;
        motionZ *= 0.80000001192092896;
        motionY -= 0.02;
        if (isCollidedHorizontally && isOffsetPositionInLiquid(motionX, ((motionY + 0.60000002384185791) - posY) + d, motionZ))
        {
            motionY = 0.30000001192092896;
        }
    }
    else if (handleLavaMovement() && !flyingPlayer)
    {
        double d1 = posY;
        moveFlying(f, f1, 0.02f);
        moveEntity(motionX, motionY, motionZ);
        motionX *= 0.5;
        motionY *= 0.5;
        motionZ *= 0.5;
        motionY -= 0.02;
        if (isCollidedHorizontally && isOffsetPositionInLiquid(motionX, ((motionY + 0.60000002384185791) - posY) + d1, motionZ))
        {
            motionY = 0.30000001192092896;
        }
    }
    else
    {
        float f2 = 0.91f;
        if (onGround)
        {
            f2 = 0.5460001f;
            int i = worldObj->getBlockId(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(boundingBox->minY) - 1, RevisionEngine::util::MathHelper::floor_double(posZ));
            if (i > 0)
            {
                f2 = Block::blocksList[i]->slipperiness * 0.91f;
            }
        }
        float f3 = 0.1627714f / (f2 * f2 * f2);
        float f4 = onGround ? landMovementFactor * f3 : jumpMovementFactor;
        moveFlying(f, f1, f4);
        f2 = 0.91f;
        if (onGround)
        {
            f2 = 0.5460001f;
            int j = worldObj->getBlockId(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(boundingBox->minY) - 1, RevisionEngine::util::MathHelper::floor_double(posZ));
            if (j > 0)
            {
                f2 = Block::blocksList[j]->slipperiness * 0.91f;
            }
        }
        if (isOnLadder())
        {
            float f5 = 0.15f;
            if (motionX < (double)(-f5))
            {
                motionX = -f5;
            }
            if (motionX > (double)f5)
            {
                motionX = f5;
            }
            if (motionZ < (double)(-f5))
            {
                motionZ = -f5;
            }
            if (motionZ > (double)f5)
            {
                motionZ = f5;
            }
            fallDistance = 0.0f;
            if (motionY < -0.14999999999999999)
            {
                motionY = -0.14999999999999999;
            }
            if (isSneaking() && motionY < 0.0)
            {
                motionY = 0.0;
            }
        }
        moveEntity(motionX, motionY, motionZ);
        if (isCollidedHorizontally && isOnLadder())
        {
            motionY = 0.20000000000000001;
        }
        motionY -= 0.080000000000000002;
        motionY *= 0.98000001907348633;
        motionX *= f2;
        motionZ *= f2;
    }
    field_705_Q = field_704_R;
    double d2 = posX - prevPosX;
    double d3 = posZ - prevPosZ;
    float f6 = RevisionEngine::util::MathHelper::sqrt_double(d2 * d2 + d3 * d3) * 4.0f;
    if (f6 > 1.0f)
    {
        f6 = 1.0f;
    }
    field_704_R += (f6 - field_704_R) * 0.4f;
    field_703_S += field_704_R;
}

bool EntityLiving::isOnLadder()
{
    int i = RevisionEngine::util::MathHelper::floor_double(posX);
    int j = RevisionEngine::util::MathHelper::floor_double(boundingBox->minY);
    int k = RevisionEngine::util::MathHelper::floor_double(posZ);
    int l = worldObj->getBlockId(i, j, k);
    return l == Block::ladder->blockID || l == Block::vine->blockID;
}

void EntityLiving::writeEntityToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setShort("Health", static_cast<std::int16_t>(health));
    nbttagcompound->setShort("HurtTime", static_cast<std::int16_t>(hurtTime));
    nbttagcompound->setShort("DeathTime", static_cast<std::int16_t>(deathTime));
    nbttagcompound->setShort("AttackTime", static_cast<std::int16_t>(attackTime));
    if (!activePotionsMap.empty())
    {
        RevisionEngine::nbt::NBTTagList* nbttaglist = new RevisionEngine::nbt::NBTTagList();
        for (const auto& entry : activePotionsMap)
        {
            PotionEffect* potioneffect = entry.second;
            RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = new RevisionEngine::nbt::NBTTagCompound();
            nbttagcompound1->setByte("Id", static_cast<std::int8_t>(potioneffect->getPotionID()));
            nbttagcompound1->setByte("Amplifier", static_cast<std::int8_t>(potioneffect->getAmplifier()));
            nbttagcompound1->setInteger("Duration", potioneffect->getDuration());
            nbttaglist->setTag(nbttagcompound1);
        }
        nbttagcompound->setTag("ActiveEffects", nbttaglist);
    }
}

void EntityLiving::readEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    health = nbttagcompound->getShort("Health");
    if (!nbttagcompound->hasKey("Health"))
    {
        health = getMaxHealth();
    }
    hurtTime = nbttagcompound->getShort("HurtTime");
    deathTime = nbttagcompound->getShort("DeathTime");
    attackTime = nbttagcompound->getShort("AttackTime");
    if (nbttagcompound->hasKey("ActiveEffects"))
    {
        RevisionEngine::nbt::NBTTagList* nbttaglist = nbttagcompound->getTagList("ActiveEffects");
        for (int i = 0; i < nbttaglist->tagCount(); i++)
        {
            RevisionEngine::nbt::NBTTagCompound* nbttagcompound1 = static_cast<RevisionEngine::nbt::NBTTagCompound*>(nbttaglist->tagAt(i));
            std::int8_t byte0 = nbttagcompound1->getByte("Id");
            std::int8_t byte1 = nbttagcompound1->getByte("Amplifier");
            int j = nbttagcompound1->getInteger("Duration");
            activePotionsMap[static_cast<int>(byte0)] = new PotionEffect(static_cast<int>(byte0), j, static_cast<int>(byte1));
        }
    }
}

bool EntityLiving::isEntityAlive()
{
    return !isDead && health > 0;
}

bool EntityLiving::canBreatheUnderwater()
{
    return false;
}

void EntityLiving::func_46010_f(float f)
{
    moveForward = f;
}

void EntityLiving::func_46003_g(bool flag)
{
    isJumping = flag;
}

float EntityLiving::func_46013_aQ()
{
    return moveSpeed;
}

void EntityLiving::onLivingUpdate()
{
    if (field_39003_d > 0)
    {
        field_39003_d--;
    }
    if (newPosRotationIncrements > 0)
    {
        double d = posX + (newPosX - posX) / (double)newPosRotationIncrements;
        double d1 = posY + (newPosY - posY) / (double)newPosRotationIncrements;
        double d2 = posZ + (newPosZ - posZ) / (double)newPosRotationIncrements;
        double d3;
        for (d3 = newRotationYaw - (double)rotationYaw; d3 < -180.0; d3 += 360.0)
        {
        }
        for (; d3 >= 180.0; d3 -= 360.0)
        {
        }
        rotationYaw += static_cast<float>(d3 / (double)newPosRotationIncrements);
        rotationPitch += static_cast<float>((newRotationPitch - (double)rotationPitch) / (double)newPosRotationIncrements);
        newPosRotationIncrements--;
        setPosition(d, d1, d2);
        setRotation(rotationYaw, rotationPitch);
        std::vector<RevisionEngine::util::AxisAlignedBB*> list1 = worldObj->getCollidingBoundingBoxes(this, boundingBox->contract(0.03125, 0.0, 0.03125));
        if (list1.size() > 0)
        {
            double d4 = 0.0;
            for (int j = 0; j < static_cast<int>(list1.size()); j++)
            {
                RevisionEngine::util::AxisAlignedBB* axisalignedbb = list1[j];
                if (axisalignedbb->maxY > d4)
                {
                    d4 = axisalignedbb->maxY;
                }
            }
            d1 += d4 - boundingBox->minY;
            setPosition(d, d1, d2);
        }
    }
    Profiler::startSection("ai");
    if (isMovementBlocked())
    {
        isJumping = false;
        moveStrafing = 0.0f;
        moveForward = 0.0f;
        randomYawVelocity = 0.0f;
    }
    else if (func_44001_ad())
    {
        if (func_46006_aR())
        {
            func_46014_aS();
        }
        else
        {
            updateEntityActionState();
            field_46015_bf = rotationYaw;
        }
    }
    Profiler::endSection();
    bool flag = isInWater();
    bool flag1 = handleLavaMovement();
    if (isJumping)
    {
        if (flag)
        {
            motionY += 0.039999999105930328;
        }
        else if (flag1)
        {
            motionY += 0.039999999105930328;
        }
        else if (onGround && field_39003_d == 0)
        {
            jump();
            field_39003_d = 10;
        }
    }
    else
    {
        field_39003_d = 0;
    }
    moveStrafing *= 0.98f;
    moveForward *= 0.98f;
    randomYawVelocity *= 0.9f;
    float f = landMovementFactor;
    float f1 = jumpMovementFactor;
    landMovementFactor *= getSpeedModifier();
    if (PocketContent::isPocketWorld(worldObj) && !isPlayer())
    {
        jumpMovementFactor *= 0.7f;
    }
    moveEntityWithHeading(moveStrafing, moveForward);
    landMovementFactor = f;
    jumpMovementFactor = f1;
    Profiler::startSection("push");
    std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(this, boundingBox->expand(0.20000000298023224, 0.0, 0.20000000298023224));
    if (list.size() > 0)
    {
        for (int i = 0; i < static_cast<int>(list.size()); i++)
        {
            Entity* entity = list[i];
            if (entity->canBePushed())
            {
                entity->applyEntityCollision(this);
            }
        }
    }
    Profiler::endSection();
}

bool EntityLiving::func_46006_aR()
{
    return false;
}

bool EntityLiving::func_44001_ad()
{
    return !worldObj->multiplayerWorld;
}

bool EntityLiving::isMovementBlocked()
{
    return health <= 0;
}

bool EntityLiving::isBlocking()
{
    return false;
}

void EntityLiving::jump()
{
    motionY = 0.41999998688697815;
    if (isPotionActive(Potion::jump))
    {
        motionY += (float)(getActivePotionEffect(Potion::jump)->getAmplifier() + 1) * 0.1f;
    }
    if (isSprinting())
    {
        float f = rotationYaw * 0.01745329f;
        motionX -= RevisionEngine::util::MathHelper::sin(f) * 0.2f;
        motionZ += RevisionEngine::util::MathHelper::cos(f) * 0.2f;
    }
    isAirBorne = true;
}

bool EntityLiving::canDespawn()
{
    return true;
}

void EntityLiving::despawnEntity()
{
    EntityPlayer* entityplayer = worldObj->getClosestPlayerToEntity(this, -1.0);
    if (entityplayer != nullptr)
    {
        double d = entityplayer->posX - posX;
        double d1 = entityplayer->posY - posY;
        double d2 = entityplayer->posZ - posZ;
        double d3 = d * d + d1 * d1 + d2 * d2;
        if (canDespawn() && d3 > 16384.0)
        {
            setEntityDead();
        }
        if (entityAge > 600 && rand->nextInt(800) == 0 && d3 > 1024.0 && canDespawn())
        {
            setEntityDead();
        }
        else if (d3 < 1024.0)
        {
            entityAge = 0;
        }
    }
}

void EntityLiving::func_46014_aS()
{
    entityAge++;
    despawnEntity();
    if (field_46020_bQ != nullptr && !field_46020_bQ->isEntityAlive())
    {
        field_46020_bQ = nullptr;
    }
    field_46019_bU->func_46115_a();
    field_46022_an->func_46069_a();
    field_46018_e->func_46034_a();
    field_46017_d->func_46142_a();
    field_46021_am->func_46130_b();
}

void EntityLiving::updateEntityActionState()
{
    entityAge++;
    worldObj->getClosestPlayerToEntity(this, -1.0);
    despawnEntity();
    moveStrafing = 0.0f;
    moveForward = 0.0f;
    float f = 8.0f;
    if (rand->nextFloat() < 0.02f)
    {
        EntityPlayer* entityplayer1 = worldObj->getClosestPlayerToEntity(this, f);
        if (entityplayer1 != nullptr)
        {
            currentTarget = entityplayer1;
            numTicksToChaseTarget = 10 + rand->nextInt(20);
        }
        else
        {
            randomYawVelocity = (rand->nextFloat() - 0.5f) * 20.0f;
        }
    }
    if (currentTarget != nullptr)
    {
        faceEntity(currentTarget, 10.0f, static_cast<float>(getVerticalFaceSpeed()));
        if (numTicksToChaseTarget-- <= 0 || currentTarget->isDead || currentTarget->getDistanceSqToEntity(this) > (double)(f * f))
        {
            currentTarget = nullptr;
        }
    }
    else
    {
        if (rand->nextFloat() < 0.05f)
        {
            randomYawVelocity = (rand->nextFloat() - 0.5f) * 20.0f;
        }
        rotationYaw += randomYawVelocity;
        rotationPitch = defaultPitch;
    }
    bool flag = isInWater();
    bool flag1 = handleLavaMovement();
    if (flag || flag1)
    {
        isJumping = rand->nextFloat() < 0.8f;
    }
}

int EntityLiving::getVerticalFaceSpeed()
{
    return 40;
}

void EntityLiving::faceEntity(Entity* entity, float f, float f1)
{
    double d = entity->posX - posX;
    double d2 = entity->posZ - posZ;
    double d1;
    if (dynamic_cast<EntityLiving*>(entity) != nullptr)
    {
        EntityLiving* entityliving = static_cast<EntityLiving*>(entity);
        d1 = (posY + (double)getEyeHeight()) - (entityliving->posY + (double)entityliving->getEyeHeight());
    }
    else
    {
        d1 = (entity->boundingBox->minY + entity->boundingBox->maxY) / 2.0 - (posY + (double)getEyeHeight());
    }
    double d3 = RevisionEngine::util::MathHelper::sqrt_double(d * d + d2 * d2);
    float f2 = static_cast<float>((RevisionEngine::util::MathHelper::atan2(d2, d) * 180.0) / 3.1415927410125732) - 90.0f;
    float f3 = static_cast<float>(-((RevisionEngine::util::MathHelper::atan2(d1, d3) * 180.0) / 3.1415927410125732));
    rotationPitch = -updateRotation(rotationPitch, f3, f1);
    rotationYaw = updateRotation(rotationYaw, f2, f);
}

bool EntityLiving::hasCurrentTarget()
{
    return currentTarget != nullptr;
}

Entity* EntityLiving::getCurrentTarget()
{
    return currentTarget;
}

void EntityLiving::setCurrentTarget(Entity* entity)
{
    currentTarget = entity;
}

float EntityLiving::updateRotation(float f, float f1, float f2)
{
    float f3;
    for (f3 = f1 - f; f3 < -180.0f; f3 += 360.0f)
    {
    }
    for (; f3 >= 180.0f; f3 -= 360.0f)
    {
    }
    if (f3 > f2)
    {
        f3 = f2;
    }
    if (f3 < -f2)
    {
        f3 = -f2;
    }
    return f + f3;
}

void EntityLiving::onEntityDeath()
{
}

bool EntityLiving::getCanSpawnHere()
{
    // Finite console/pocket maps do not simulate anything beyond their border:
    // a spawn attempt that lands in the continuation terrain is discarded.
    if (!worldObj->isWithinWorldBounds(util::MathHelper::floor_double(posX), util::MathHelper::floor_double(posZ)))
    {
        return false;
    }
    return worldObj->checkIfAABBIsClear(boundingBox) && worldObj->getCollidingBoundingBoxes(this, boundingBox).size() == 0 && !worldObj->getIsAnyLiquid(boundingBox);
}

void EntityLiving::finalizeMobSpawn()
{
}

void EntityLiving::kill()
{
    attackEntityFrom(DamageSource::outOfWorld, 4);
}

float EntityLiving::getSwingProgress(float f)
{
    float f1 = swingProgress - prevSwingProgress;
    if (f1 < 0.0f)
    {
        f1++;
    }
    return prevSwingProgress + f1 * f;
}

void EntityLiving::swing()
{
    // The Monster Attack Animation option removes the swing for every
    // non-player entity, not just its body-yaw adjustment. Players keep their
    // own swingItem animation, which never goes through this method.
    if (!isPlayer() && !util::EnvironmentMode::monsterAttackAnimationEnabled())
    {
        return;
    }
    if (!swinging || swingTime >= 3 || swingTime < 0)
    {
        // Pocket's swing starts at -1 so the first update advances it to 0.
        swingTime = -1;
        swinging = true;
    }
}

RevisionEngine::util::Vec3D* EntityLiving::getPosition(float f)
{
    if (f == 1.0f)
    {
        return RevisionEngine::util::Vec3D::createVector(posX, posY, posZ);
    }
    else
    {
        double d = prevPosX + (posX - prevPosX) * (double)f;
        double d1 = prevPosY + (posY - prevPosY) * (double)f;
        double d2 = prevPosZ + (posZ - prevPosZ) * (double)f;
        return RevisionEngine::util::Vec3D::createVector(d, d1, d2);
    }
}

RevisionEngine::util::Vec3D* EntityLiving::getLookVec()
{
    return getLook(1.0f);
}

RevisionEngine::util::Vec3D* EntityLiving::getLook(float f)
{
    if (f == 1.0f)
    {
        float f1 = RevisionEngine::util::MathHelper::cos(-rotationYaw * 0.01745329f - 3.141593f);
        float f3 = RevisionEngine::util::MathHelper::sin(-rotationYaw * 0.01745329f - 3.141593f);
        float f5 = -RevisionEngine::util::MathHelper::cos(-rotationPitch * 0.01745329f);
        float f7 = RevisionEngine::util::MathHelper::sin(-rotationPitch * 0.01745329f);
        return RevisionEngine::util::Vec3D::createVector(f3 * f5, f7, f1 * f5);
    }
    else
    {
        float f2 = prevRotationPitch + (rotationPitch - prevRotationPitch) * f;
        float f4 = prevRotationYaw + (rotationYaw - prevRotationYaw) * f;
        float f6 = RevisionEngine::util::MathHelper::cos(-f4 * 0.01745329f - 3.141593f);
        float f8 = RevisionEngine::util::MathHelper::sin(-f4 * 0.01745329f - 3.141593f);
        float f9 = -RevisionEngine::util::MathHelper::cos(-f2 * 0.01745329f);
        float f10 = RevisionEngine::util::MathHelper::sin(-f2 * 0.01745329f);
        return RevisionEngine::util::Vec3D::createVector(f8 * f9, f10, f6 * f9);
    }
}

float EntityLiving::func_35159_aC()
{
    return 1.0f;
}

RevisionEngine::util::MovingObjectPosition* EntityLiving::rayTrace(double d, float f)
{
    return rayTrace(d, f, false);
}

RevisionEngine::util::MovingObjectPosition* EntityLiving::rayTrace(double d, float f, bool includeLiquid)
{
    RevisionEngine::util::Vec3D* vec3d = getPosition(f);
    RevisionEngine::util::Vec3D* vec3d1 = getLook(f);
    RevisionEngine::util::Vec3D* vec3d2 = vec3d->addVector(vec3d1->xCoord * d, vec3d1->yCoord * d, vec3d1->zCoord * d);
    // This is the camera/crosshair ray (EntityRenderer::getMouseOver).
    // It must not select the console illusion ring or the fake continuation blocks.
    return worldObj->rayTraceBlocksForPlayer(vec3d, vec3d2, includeLiquid);
}

int EntityLiving::getMaxSpawnedInChunk()
{
    return 4;
}

ItemStack* EntityLiving::getHeldItem()
{
    return nullptr;
}

void EntityLiving::handleHealthUpdate(std::int8_t byte0)
{
    if (byte0 == 2)
    {
        field_704_R = 1.5f;
        heartsLife = heartsHalvesLife;
        hurtTime = maxHurtTime = 10;
        attackedAtYaw = 0.0f;
        worldObj->playSoundAtEntity(this, getHurtSound(), getSoundVolume(), (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f);
        attackEntityFrom(DamageSource::generic, 0);
    }
    else if (byte0 == 3)
    {
        worldObj->playSoundAtEntity(this, getDeathSound(), getSoundVolume(), (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f);
        health = 0;
        onDeath(DamageSource::generic);
    }
    else
    {
        Entity::handleHealthUpdate(byte0);
    }
}

bool EntityLiving::isPlayerSleeping()
{
    return false;
}

int EntityLiving::getItemIcon(ItemStack* itemstack, int i)
{
    (void)i;
    return itemstack->getIconIndex();
}

void EntityLiving::updatePotionEffects()
{
    for (auto it = activePotionsMap.begin(); it != activePotionsMap.end();)
    {
        PotionEffect* potioneffect = it->second;
        if (!potioneffect->onUpdate(this) && !worldObj->multiplayerWorld)
        {
            it = activePotionsMap.erase(it);
            onFinishedPotionEffect(potioneffect);
        }
        else
        {
            ++it;
        }
    }
    if (field_39001_b)
    {
        if (!worldObj->multiplayerWorld)
        {
            if (!activePotionsMap.empty())
            {
                std::vector<PotionEffect> effects;
                for (const auto& entry : activePotionsMap)
                {
                    effects.push_back(*entry.second);
                }
                int i = PotionHelper::func_40354_a(effects);
                dataWatcher->updateObject(8, static_cast<std::int32_t>(i));
            }
            else
            {
                dataWatcher->updateObject(8, static_cast<std::int32_t>(0));
            }
        }
        field_39001_b = false;
    }
    if (rand->nextBoolean())
    {
        int j = dataWatcher->getWatchableObjectInt(8);
        if (j > 0)
        {
            double d = (double)(j >> 16 & 0xff) / 255.0;
            double d1 = (double)(j >> 8 & 0xff) / 255.0;
            double d2 = (double)(j >> 0 & 0xff) / 255.0;
            worldObj->spawnParticle("mobSpell", posX + (rand->nextDouble() - 0.5) * (double)width, (posY + rand->nextDouble() * (double)height) - (double)yOffset, posZ + (rand->nextDouble() - 0.5) * (double)width, d, d1, d2);
        }
    }
}

void EntityLiving::func_40112_aN()
{
    for (auto it = activePotionsMap.begin(); it != activePotionsMap.end();)
    {
        PotionEffect* potioneffect = it->second;
        if (!worldObj->multiplayerWorld)
        {
            it = activePotionsMap.erase(it);
            onFinishedPotionEffect(potioneffect);
        }
        else
        {
            ++it;
        }
    }
}

std::vector<PotionEffect*> EntityLiving::func_40118_aO()
{
    std::vector<PotionEffect*> effects;
    for (const auto& entry : activePotionsMap)
    {
        effects.push_back(entry.second);
    }
    return effects;
}

bool EntityLiving::isPotionActive(Potion* potion)
{
    return activePotionsMap.find(potion->id) != activePotionsMap.end();
}

PotionEffect* EntityLiving::getActivePotionEffect(Potion* potion)
{
    return activePotionsMap[potion->id];
}

void EntityLiving::addPotionEffect(PotionEffect* potioneffect)
{
    // Beta 1.7.3 predates potions.
    if (worldObj != nullptr && worldObj->usesLegacyFeatureRules())
    {
        return;
    }
    if (!func_40126_a(potioneffect))
    {
        return;
    }
    if (activePotionsMap.find(potioneffect->getPotionID()) != activePotionsMap.end())
    {
        activePotionsMap[potioneffect->getPotionID()]->combine(*potioneffect);
        onChangedPotionEffect(activePotionsMap[potioneffect->getPotionID()]);
    }
    else
    {
        activePotionsMap[potioneffect->getPotionID()] = potioneffect;
        onNewPotionEffect(potioneffect);
    }
}

bool EntityLiving::func_40126_a(PotionEffect* potioneffect)
{
    if (getCreatureAttribute() == EnumCreatureAttribute::undead)
    {
        int i = potioneffect->getPotionID();
        if (i == Potion::regeneration->id || i == Potion::poison->id)
        {
            return false;
        }
    }
    return true;
}

bool EntityLiving::isEntityUndead()
{
    return getCreatureAttribute() == EnumCreatureAttribute::undead;
}

void EntityLiving::removePotionEffect(int i)
{
    activePotionsMap.erase(i);
}

void EntityLiving::onNewPotionEffect(PotionEffect* potioneffect)
{
    (void)potioneffect;
    field_39001_b = true;
}

void EntityLiving::onChangedPotionEffect(PotionEffect* potioneffect)
{
    (void)potioneffect;
    field_39001_b = true;
}

void EntityLiving::onFinishedPotionEffect(PotionEffect* potioneffect)
{
    (void)potioneffect;
    field_39001_b = true;
}

float EntityLiving::getSpeedModifier()
{
    float f = 1.0f;
    if (isPotionActive(Potion::moveSpeed))
    {
        f *= 1.0f + 0.2f * (float)(getActivePotionEffect(Potion::moveSpeed)->getAmplifier() + 1);
    }
    if (isPotionActive(Potion::moveSlowdown))
    {
        f *= 1.0f - 0.15f * (float)(getActivePotionEffect(Potion::moveSlowdown)->getAmplifier() + 1);
    }
    // Pocket returns 0.7 for every mob. The local player
    // overrides it with 1.0, so player movement is unaffected.
    if (PocketContent::isPocketWorld(worldObj) && !isPlayer())
    {
        f *= 0.7f;
    }
    return f;
}

void EntityLiving::teleportToLocation(double d, double d1, double d2)
{
    setLocationAndAngles(d, d1, d2, rotationYaw, rotationPitch);
}

bool EntityLiving::isChild()
{
    return false;
}

EnumCreatureAttribute EntityLiving::getCreatureAttribute() const
{
    return EnumCreatureAttribute::undefined;
}

void EntityLiving::func_41005_b(ItemStack* itemstack)
{
    worldObj->playSoundAtEntity(this, "random.break", 0.8f, 0.8f + worldObj->rand->nextFloat() * 0.4f);
    for (int i = 0; i < 5; i++)
    {
        RevisionEngine::util::Vec3D* vec3d = RevisionEngine::util::Vec3D::createVector(((double)rand->nextFloat() - 0.5) * 0.10000000000000001, rand->nextDouble() * 0.10000000000000001 + 0.10000000000000001, 0.0);
        vec3d->rotateAroundX((-rotationPitch * 3.141593f) / 180.0f);
        vec3d->rotateAroundY((-rotationYaw * 3.141593f) / 180.0f);
        RevisionEngine::util::Vec3D* vec3d1 = RevisionEngine::util::Vec3D::createVector(((double)rand->nextFloat() - 0.5) * 0.29999999999999999, (double)(-rand->nextFloat()) * 0.59999999999999998 - 0.29999999999999999, 0.59999999999999998);
        vec3d1->rotateAroundX((-rotationPitch * 3.141593f) / 180.0f);
        vec3d1->rotateAroundY((-rotationYaw * 3.141593f) / 180.0f);
        vec3d1 = vec3d1->addVector(posX, posY + (double)getEyeHeight(), posZ);
        worldObj->spawnParticle("iconcrack_" + std::to_string(itemstack->getItem()->shiftedIndex), vec3d1->xCoord, vec3d1->yCoord, vec3d1->zCoord, vec3d->xCoord, vec3d->yCoord + 0.050000000000000003, vec3d->zCoord);
    }
}

} // namespace RevisionEngine
