#include "world/entity/monster/EntityDragon.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockEndPortal.h"
#include "world/entity/DamageSource.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/DragonPart.h"
#include "world/entity/projectile/EntityDragonFireball.h"
#include "world/entity/EntityEnderCrystal.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/EntityXPOrb.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/EnvironmentMode.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace RevisionEngine
{

namespace
{
constexpr double PERCH_CENTER_X = 0.5;
constexpr double PERCH_CENTER_Z = 0.5;
}

EntityDragon::EntityDragon(World* world) : EntityDragonBase(world), targetX(0.0), targetY(0.0), targetZ(0.0), field_40164_e(-1), field_40173_aw(0.0f), field_40172_ax(0.0f), field_40163_ay(true), field_40161_az(false), field_40178_aA(0), healingEnderCrystal(nullptr), remainingCrystalsCount(8), target(nullptr), attackTarget(nullptr), actionTicks(200), fireballCharge(0), sittingDamageReceived(0), flameAttacks(0), holdingPatternClockwise(true), growlTimer(100), holdingPatternAngle(0.0), previousFlapCos(0.0f), pathCursor(0), pathHasFinal(false), pathFinalX(0.0), pathFinalY(0.0), pathFinalZ(0.0)
{
    for (int i = 0; i < 64; i++)
    {
        field_40162_d[i][0] = 0.0;
        field_40162_d[i][1] = 0.0;
        field_40162_d[i][2] = 0.0;
    }
    for (int i = 0; i < 24; ++i)
    {
        nodeAdjacency[i] = 0;
    }
    maxHealth = 200;
    entityInit();
    setEntityHealth(maxHealth);
    texture = "/mob/enderdragon/ender.png";
    setSize(16.0f, 8.0f);
    noClip = true;
    immuneToFire = true;
    targetY = 100.0;
    ignoreFrustumCheck = true;
    dragonPartArray[0] = dragonPartHead = new DragonPart(this, "head", 6.0f, 6.0f);
    dragonPartArray[1] = dragonPartNeck = new DragonPart(this, "neck", 6.0f, 6.0f);
    dragonPartArray[2] = dragonPartBody = new DragonPart(this, "body", 8.0f, 8.0f);
    dragonPartArray[3] = field_40170_ar = new DragonPart(this, "tail", 4.0f, 4.0f);
    dragonPartArray[4] = field_40169_as = new DragonPart(this, "tail", 4.0f, 4.0f);
    dragonPartArray[5] = field_40168_at = new DragonPart(this, "tail", 4.0f, 4.0f);
    dragonPartArray[6] = field_40175_au = new DragonPart(this, "wing", 4.0f, 4.0f);
    dragonPartArray[7] = field_40174_av = new DragonPart(this, "wing", 4.0f, 4.0f);
    dragonPartArray[8] = nullptr;
    experienceValue = 12000;
}

const std::string EntityDragon::getEntityString()
{
    return "EnderDragon"; // Jean
}

std::string EntityDragon::getEntityTexture()
{
    if (util::EnvironmentMode::isBeta())
    {
        return "/mob/enderdragon/body.png";
    }
    if (util::EnvironmentMode::isBetaTerrain())
    {
        return "/mob/enderdragon/dragon.png";
    }
    return EntityLiving::getEntityTexture();
}

void EntityDragon::entityInit()
{
    EntityDragonBase::entityInit();
    dataWatcher->addObject(16, static_cast<std::int32_t>(maxHealth));
    dataWatcher->addObject(17, static_cast<std::int32_t>(0));
}

void EntityDragon::func_40160_a(int i, float f, double out[3])
{
    if (health <= 0)
    {
        f = 0.0f;
    }
    f = 1.0f - f;
    int j = field_40164_e - i * 1 & 0x3f;
    int k = field_40164_e - i * 1 - 1 & 0x3f;
    double d = field_40162_d[j][0];
    double d1;
    for (d1 = field_40162_d[k][0] - d; d1 < -180.0; d1 += 360.0)
    {
    }
    for (; d1 >= 180.0; d1 -= 360.0)
    {
    }
    out[0] = d + d1 * (double)f;
    d = field_40162_d[j][1];
    d1 = field_40162_d[k][1] - d;
    out[1] = d + d1 * (double)f;
    out[2] = field_40162_d[j][2] + (field_40162_d[k][2] - field_40162_d[j][2]) * (double)f;
}

void EntityDragon::onLivingUpdate()
{
    field_40173_aw = field_40172_ax;
    if (!worldObj->multiplayerWorld)
    {
        dataWatcher->updateObject(16, static_cast<std::int32_t>(health));
    }
    if (health <= 0)
    {
        float f = (rand->nextFloat() - 0.5f) * 8.0f;
        float f2 = (rand->nextFloat() - 0.5f) * 4.0f;
        float f4 = (rand->nextFloat() - 0.5f) * 8.0f;
        worldObj->spawnParticle("largeexplode", posX + (double)f, posY + 2.0 + (double)f2, posZ + (double)f4, 0.0, 0.0, 0.0);
        return;
    }
    if (!worldObj->multiplayerWorld)
    {
        updateDragonAction();
    }
    float flapCos = RevisionEngine::util::MathHelper::cos(field_40172_ax * 3.1415927f * 2.0f);
    if (previousFlapCos <= -0.3f && flapCos >= -0.3f)
    {
        worldObj->playSoundAtEntity(this, "mob.enderdragon.wings", 1.0f, 0.8f + rand->nextFloat() * 0.3f);
    }
    if (!isVulnerable())
    {
        if (--growlTimer <= 0)
        {
            worldObj->playSoundAtEntity(this, "mob.enderdragon.growl", 0.5f, 0.8f + rand->nextFloat() * 0.3f);
            growlTimer = 200 + rand->nextInt(200);
        }
    }
    else if (getAction() == SITTING_ATTACKING)
    {
        worldObj->playSoundAtEntity(this, "mob.enderdragon.growl", 0.5f, 0.8f + rand->nextFloat() * 0.3f);
    }
    previousFlapCos = flapCos;
    func_41011_ay();
    float f1 = 0.2f / (RevisionEngine::util::MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ) * 10.0f + 1.0f);
    f1 *= static_cast<float>(std::pow(2.0, motionY));
    if (isVulnerable())
    {
        // Perched dragons have a fixed, slower wing cadence.
        field_40172_ax += 0.1f;
    }
    else if (field_40161_az)
    {
        field_40172_ax += f1 * 0.5f;
    }
    else
    {
        field_40172_ax += f1;
    }
    for (; rotationYaw >= 180.0f; rotationYaw -= 360.0f)
    {
    }
    for (; rotationYaw < -180.0f; rotationYaw += 360.0f)
    {
    }
    if (field_40164_e < 0)
    {
        for (int i = 0; i < 64; i++)
        {
            field_40162_d[i][0] = rotationYaw;
            field_40162_d[i][1] = posY;
        }
    }
    if (++field_40164_e == 64)
    {
        field_40164_e = 0;
    }
    field_40162_d[field_40164_e][0] = rotationYaw;
    field_40162_d[field_40164_e][1] = posY;
    if (worldObj->multiplayerWorld)
    {
        if (newPosRotationIncrements > 0)
        {
            double d = posX + (newPosX - posX) / (double)newPosRotationIncrements;
            double d2 = posY + (newPosY - posY) / (double)newPosRotationIncrements;
            double d4 = posZ + (newPosZ - posZ) / (double)newPosRotationIncrements;
            double d6;
            for (d6 = newRotationYaw - (double)rotationYaw; d6 < -180.0; d6 += 360.0)
            {
            }
            for (; d6 >= 180.0; d6 -= 360.0)
            {
            }
            rotationYaw += static_cast<float>(d6 / (double)newPosRotationIncrements);
            rotationPitch += static_cast<float>((newRotationPitch - (double)rotationPitch) / (double)newPosRotationIncrements);
            newPosRotationIncrements--;
            setPosition(d, d2, d4);
            setRotation(rotationYaw, rotationPitch);
        }
    }
    else
    {
        if (isVulnerable())
        {
            // Console never snaps a sitting dragon to the podium.
            // The landing approach physically flies it to the final path node;
            // once perched, only scanning rotates it toward a player.
            motionX = motionY = motionZ = 0.0;
            randomYawVelocity = 0.0f;
            if (getAction() == SITTING_SCANNING)
            {
                updatePerchRotation();
            }
        }
        else
        {
        double d1 = targetX - posX;
        double d3 = targetY - posY;
        double d5 = targetZ - posZ;
        double d7 = d1 * d1 + d3 * d3 + d5 * d5;
        if (target != nullptr)
        {
            targetX = target->posX;
            targetZ = target->posZ;
            double d8 = targetX - posX;
            double d10 = targetZ - posZ;
            double d12 = std::sqrt(d8 * d8 + d10 * d10);
            double d13 = (0.40000000596046448 + d12 / 80.0) - 1.0;
            if (d13 > 10.0)
            {
                d13 = 10.0;
            }
            targetY = target->boundingBox->minY + d13;
        }
        else
        {
            // Path targets are kept stable;  console adds no per-tick
            // gaussian drift while following a node.
        }
        if (field_40163_ay || d7 < 100.0 || d7 > 22500.0 || isCollidedHorizontally || isCollidedVertically)
        {
            func_41006_aA();
        }
        d3 /= RevisionEngine::util::MathHelper::sqrt_double(d1 * d1 + d5 * d5);
        float f10 = getAction() == LANDING ? 1.5f : 0.6f;
        if (d3 < (double)(-f10))
        {
            d3 = -f10;
        }
        if (d3 > (double)f10)
        {
            d3 = f10;
        }
        motionY += d3 * 0.10000000149011612;
        for (; rotationYaw < -180.0f; rotationYaw += 360.0f)
        {
        }
        for (; rotationYaw >= 180.0f; rotationYaw -= 360.0f)
        {
        }
        double d9 = 180.0 - (RevisionEngine::util::MathHelper::atan2(d1, d5) * 180.0) / 3.1415927410125732;
        double d11;
        for (d11 = d9 - (double)rotationYaw; d11 < -180.0; d11 += 360.0)
        {
        }
        for (; d11 >= 180.0; d11 -= 360.0)
        {
        }
        if (d11 > 50.0)
        {
            d11 = 50.0;
        }
        if (d11 < -50.0)
        {
            d11 = -50.0;
        }
        RevisionEngine::util::Vec3D* vec3d = RevisionEngine::util::Vec3D::createVector(targetX - posX, targetY - posY, targetZ - posZ)->normalize();
        RevisionEngine::util::Vec3D* vec3d1 = RevisionEngine::util::Vec3D::createVector((double)RevisionEngine::util::MathHelper::sin((rotationYaw * 3.141593f) / 180.0f), motionY, (double)(-RevisionEngine::util::MathHelper::cos((rotationYaw * 3.141593f) / 180.0f)))->normalize();
        float f18 = (float)(vec3d1->dotProduct(*vec3d) + 0.5) / 1.5f;
        if (f18 < 0.0f)
        {
            f18 = 0.0f;
        }
        randomYawVelocity *= 0.8f;
        float f19 = RevisionEngine::util::MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ) * 1.0f + 1.0f;
        double d14 = std::sqrt(motionX * motionX + motionZ * motionZ) * 1.0 + 1.0;
        if (d14 > 40.0)
        {
            d14 = 40.0;
        }
        randomYawVelocity += static_cast<float>(d11 * (0.69999998807907104 / d14 / (double)f19));
        rotationYaw += randomYawVelocity * 0.1f;
        float f20 = (float)(2.0 / (d14 + 1.0));
        float f21 = 0.06f;
        moveFlying(0.0f, -1.0f, f21 * (f18 * f20 + (1.0f - f20)));
        if (field_40161_az)
        {
            moveEntity(motionX * 0.80000001192092896, motionY * 0.80000001192092896, motionZ * 0.80000001192092896);
        }
        else
        {
            moveEntity(motionX, motionY, motionZ);
        }
        RevisionEngine::util::Vec3D* vec3d2 = RevisionEngine::util::Vec3D::createVector(motionX, motionY, motionZ)->normalize();
        float f22 = (float)(vec3d2->dotProduct(*vec3d1) + 1.0) / 2.0f;
        f22 = 0.8f + 0.15f * f22;
        motionX *= f22;
        motionZ *= f22;
        motionY *= 0.9100000262260437;
        }
    }
    renderYawOffset = rotationYaw;
    dragonPartHead->width = dragonPartHead->height = 1.0f;
    dragonPartNeck->width = dragonPartNeck->height = 3.0f;
    field_40170_ar->width = field_40170_ar->height = 2.0f;
    field_40169_as->width = field_40169_as->height = 2.0f;
    field_40168_at->width = field_40168_at->height = 2.0f;
    dragonPartBody->height = 3.0f;
    dragonPartBody->width = 5.0f;
    field_40175_au->height = 2.0f;
    field_40175_au->width = 4.0f;
    field_40174_av->height = 3.0f;
    field_40174_av->width = 4.0f;
    float f3 = 0.0f;
    {
        double a5[3];
        double a10[3];
        func_40160_a(5, 1.0f, a5);
        func_40160_a(10, 1.0f, a10);
        f3 = (((static_cast<float>(a5[1] - a10[1]) * 10.0f) / 180.0f) * 3.141593f);
    }
    float f5 = RevisionEngine::util::MathHelper::cos(f3);
    float f6 = RevisionEngine::util::MathHelper::sin(f3); // Console uses positive sin(tilt) for the part offsets
    float f7 = (rotationYaw * 3.141593f) / 180.0f;
    float f8 = RevisionEngine::util::MathHelper::sin(f7);
    float f9 = RevisionEngine::util::MathHelper::cos(f7);
    dragonPartBody->onUpdate();
    dragonPartBody->setLocationAndAngles(posX + (double)(f8 * 0.5f), posY, posZ - (double)(f9 * 0.5f), 0.0f, 0.0f);
    field_40175_au->onUpdate();
    field_40175_au->setLocationAndAngles(posX + (double)(f9 * 4.5f), posY + 2.0, posZ + (double)(f8 * 4.5f), 0.0f, 0.0f);
    field_40174_av->onUpdate();
    field_40174_av->setLocationAndAngles(posX - (double)(f9 * 4.5f), posY + 2.0, posZ - (double)(f8 * 4.5f), 0.0f, 0.0f);
    if (!worldObj->multiplayerWorld)
    {
        func_41007_az();
    }
    if (!worldObj->multiplayerWorld && maxHurtTime == 0)
    {
        func_41008_a(worldObj->getEntitiesWithinAABBExcludingEntity(this, field_40175_au->boundingBox->expand(4.0, 2.0, 4.0)->offset(0.0, -2.0, 0.0)));
        func_41008_a(worldObj->getEntitiesWithinAABBExcludingEntity(this, field_40174_av->boundingBox->expand(4.0, 2.0, 4.0)->offset(0.0, -2.0, 0.0)));
        func_41009_b(worldObj->getEntitiesWithinAABBExcludingEntity(this, dragonPartHead->boundingBox->expand(1.0, 1.0, 1.0)));
        func_41009_b(worldObj->getEntitiesWithinAABBExcludingEntity(this, dragonPartNeck->boundingBox->expand(1.0, 1.0, 1.0)));
    }
    double ad[3];
    func_40160_a(5, 1.0f, ad);
    const double headYOffset = getHeadYOffset(); // Console uses a dedicated -1 offset for the head/neck while the dragon is perched.
    float f11 = RevisionEngine::util::MathHelper::sin((rotationYaw * 3.141593f) / 180.0f - randomYawVelocity * 0.01f);
    float f12 = RevisionEngine::util::MathHelper::cos((rotationYaw * 3.141593f) / 180.0f - randomYawVelocity * 0.01f);
    dragonPartNeck->onUpdate();
    dragonPartNeck->setLocationAndAngles(posX + (double)(f11 * 5.5f * f5), posY + headYOffset + (double)(f6 * 5.5f), posZ - (double)(f12 * 5.5f * f5), 0.0f, 0.0f);
    dragonPartHead->onUpdate();
    dragonPartHead->setLocationAndAngles(posX + (double)(f11 * 6.5f * f5), posY + headYOffset + (double)(f6 * 6.5f), posZ - (double)(f12 * 6.5f * f5), 0.0f, 0.0f);
    for (int j = 0; j < 3; j++)
    {
        DragonPart* dragonpart = nullptr;
        if (j == 0)
        {
            dragonpart = field_40170_ar;
        }
        if (j == 1)
        {
            dragonpart = field_40169_as;
        }
        if (j == 2)
        {
            dragonpart = field_40168_at;
        }
        double ad2[3];
        func_40160_a(12 + j * 2, 1.0f, ad2);
        float f13 = (rotationYaw * 3.141593f) / 180.0f + ((func_40159_b(ad2[0] - ad[0]) * 3.141593f) / 180.0f) * 1.0f;
        float f14 = RevisionEngine::util::MathHelper::sin(f13);
        float f15 = RevisionEngine::util::MathHelper::cos(f13);
        float f16 = 1.5f;
        float f17 = (float)(j + 1) * 2.0f;
        dragonpart->onUpdate();
        dragonpart->setLocationAndAngles(posX - (double)((f8 * f16 + f14 * f17) * f5), ((posY + (ad2[1] - ad[1]) * 1.0) - (double)((f17 + f16) * f6)) + 1.5, posZ + (double)((f9 * f16 + f15 * f17) * f5), 0.0f, 0.0f);
    }

    const int breathAction = getAction();
    if (breathAction == LANDING)
    {
        spawnBreathParticles();
    }
    else if (breathAction == SITTING_FLAMING)
    {
        if (ticksExisted % 2 == 0)
        {
            spawnBreathParticles();
        }
        if (!worldObj->multiplayerWorld && actionTicks < 50)
        {
            damageBreathTargets();
        }
    }
    if (!worldObj->multiplayerWorld)
    {
        field_40161_az = func_40158_a(dragonPartHead->boundingBox) | func_40158_a(dragonPartNeck->boundingBox) | func_40158_a(dragonPartBody->boundingBox);
    }
}

void EntityDragon::func_41011_ay()
{
    if (healingEnderCrystal != nullptr)
    {
        if (healingEnderCrystal->isDead)
        {
            if (!worldObj->multiplayerWorld)
            {
                attackEntityFromPart(dragonPartHead, DamageSource::explosion, 10);
            }
            healingEnderCrystal = nullptr;
        }
        else if (ticksExisted % 10 == 0 && health < maxHealth)
        {
            health++;
        }
    }
    if (rand->nextInt(10) == 0)
    {
        float f = 32.0f;
        std::vector<Entity*>& list = worldObj->getEntitiesWithinAABB<EntityEnderCrystal>(boundingBox->expand(f, f, f));
        EntityEnderCrystal* entityendercrystal = nullptr;
        double d = 1.7976931348623157E+308;
        for (Entity* e : list)
        {
            double d1 = e->getDistanceSqToEntity(this);
            if (d1 < d)
            {
                d = d1;
                entityendercrystal = static_cast<EntityEnderCrystal*>(e);
            }
        }
        healingEnderCrystal = entityendercrystal;
    }
}

void EntityDragon::func_41007_az()
{
    if (ticksExisted % 20 == 0)
    {
        RevisionEngine::util::Vec3D* vec3d = getLook(1.0f);
        (void)vec3d;
    }
}

void EntityDragon::func_41008_a(std::vector<Entity*>& list)
{
    double d = (dragonPartBody->boundingBox->minX + dragonPartBody->boundingBox->maxX) / 2.0;
    double d1 = (dragonPartBody->boundingBox->minZ + dragonPartBody->boundingBox->maxZ) / 2.0;
    for (Entity* e : list)
    {
        if (dynamic_cast<EntityLiving*>(e) != nullptr)
        {
            double d2 = e->posX - d;
            double d3 = e->posZ - d1;
            double d4 = d2 * d2 + d3 * d3;
            e->addVelocity((d2 / d4) * 4.0, 0.20000000298023224, (d3 / d4) * 4.0);
        }
    }
}

void EntityDragon::func_41009_b(std::vector<Entity*>& list)
{
    for (Entity* e : list)
    {
        EntityLiving* entityliving = dynamic_cast<EntityLiving*>(e);
        if (entityliving != nullptr)
        {
            entityliving->attackEntityFrom(DamageSource::causeMobDamage(this), 10);
        }
    }
}

void EntityDragon::initNodes()
{
    if (!nodes.empty())
    {
        return;
    }

    const double PI = 3.14159265358979323846;
    nodes.reserve(24);
    for (int i = 0; i < 24; ++i)
    {
        double angle = 0.0;
        double radius = 0.0;
        int yAdjustment = 5;
        if (i < 12)
        {
            angle = 2.0 * (-PI + (PI / 12.0) * i);
            radius = 60.0;
        }
        else if (i < 20)
        {
            angle = 2.0 * (-PI + (PI / 8.0) * (i - 12));
            radius = 40.0;
            yAdjustment += 10;
        }
        else
        {
            angle = 2.0 * (-PI + (PI / 4.0) * (i - 20));
            radius = 20.0;
        }

        int nodeX = static_cast<int>(radius * std::cos(angle));
        int nodeZ = static_cast<int>(radius * std::sin(angle));
        int ground = worldObj->getTopSolidOrLiquidBlock(nodeX, nodeZ);
        int nodeY = std::max(worldObj->seaLevel + 10, ground + yAdjustment);
        nodes.push_back({static_cast<double>(nodeX), static_cast<double>(nodeY), static_cast<double>(nodeZ)});
    }

    // Console ring adjacency: 0-11 are the outer ring, 12-19 the middle ring and 20-23 the inner ring.
    nodeAdjacency[0] = (1 << 11) | (1 << 1) | (1 << 12);
    nodeAdjacency[1] = (1 << 0) | (1 << 2) | (1 << 13);
    nodeAdjacency[2] = (1 << 1) | (1 << 3) | (1 << 13);
    nodeAdjacency[3] = (1 << 2) | (1 << 4) | (1 << 14);
    nodeAdjacency[4] = (1 << 3) | (1 << 5) | (1 << 15);
    nodeAdjacency[5] = (1 << 4) | (1 << 6) | (1 << 15);
    nodeAdjacency[6] = (1 << 5) | (1 << 7) | (1 << 16);
    nodeAdjacency[7] = (1 << 6) | (1 << 8) | (1 << 17);
    nodeAdjacency[8] = (1 << 7) | (1 << 9) | (1 << 17);
    nodeAdjacency[9] = (1 << 8) | (1 << 10) | (1 << 18);
    nodeAdjacency[10] = (1 << 9) | (1 << 11) | (1 << 19);
    nodeAdjacency[11] = (1 << 10) | (1 << 0) | (1 << 19);
    nodeAdjacency[12] = (1 << 0) | (1 << 13) | (1 << 20) | (1 << 19);
    nodeAdjacency[13] = (1 << 1) | (1 << 2) | (1 << 14) | (1 << 21) | (1 << 20) | (1 << 12);
    nodeAdjacency[14] = (1 << 3) | (1 << 15) | (1 << 21) | (1 << 13);
    nodeAdjacency[15] = (1 << 4) | (1 << 5) | (1 << 16) | (1 << 22) | (1 << 21) | (1 << 14);
    nodeAdjacency[16] = (1 << 6) | (1 << 17) | (1 << 22) | (1 << 15);
    nodeAdjacency[17] = (1 << 7) | (1 << 8) | (1 << 18) | (1 << 23) | (1 << 22) | (1 << 16);
    nodeAdjacency[18] = (1 << 9) | (1 << 19) | (1 << 23) | (1 << 17);
    nodeAdjacency[19] = (1 << 10) | (1 << 11) | (1 << 12) | (1 << 20) | (1 << 23) | (1 << 18);
    nodeAdjacency[20] = (1 << 12) | (1 << 13) | (1 << 21) | (1 << 22) | (1 << 23) | (1 << 19);
    nodeAdjacency[21] = (1 << 14) | (1 << 15) | (1 << 22) | (1 << 23) | (1 << 20) | (1 << 13);
    nodeAdjacency[22] = (1 << 15) | (1 << 16) | (1 << 17) | (1 << 23) | (1 << 20) | (1 << 21);
    nodeAdjacency[23] = (1 << 17) | (1 << 18) | (1 << 19) | (1 << 20) | (1 << 21) | (1 << 22);
}

int EntityDragon::findClosestNode(double x, double y, double z)
{
    initNodes();
    int start = remainingCrystalsCount <= 0 ? 12 : 0;
    int closest = start;
    double closestDist = 1.0e30;
    for (int i = start; i < static_cast<int>(nodes.size()); ++i)
    {
        double dx = nodes[i].x - x;
        double dy = nodes[i].y - y;
        double dz = nodes[i].z - z;
        double dist = dx * dx + dy * dy + dz * dz;
        if (dist < closestDist)
        {
            closestDist = dist;
            closest = i;
        }
    }
    return closest;
}

int EntityDragon::findClosestNode()
{
    return findClosestNode(posX, posY, posZ);
}

std::vector<int> EntityDragon::findPath(int startIndex, int endIndex)
{
    initNodes();
    std::vector<int> path;
    if (startIndex < 0 || startIndex >= static_cast<int>(nodes.size()) || endIndex < 0 || endIndex >= static_cast<int>(nodes.size()))
    {
        return path;
    }
    if (startIndex == endIndex)
    {
        path.push_back(endIndex);
        return path;
    }

    double dist[24];
    int previous[24];
    bool visited[24];
    for (int i = 0; i < 24; ++i)
    {
        dist[i] = 1.0e30;
        previous[i] = -1;
        visited[i] = false;
    }
    dist[startIndex] = 0.0;

    for (int count = 0; count < 24; ++count)
    {
        int u = -1;
        double best = 1.0e30;
        for (int i = 0; i < 24; ++i)
        {
            if (!visited[i] && dist[i] < best)
            {
                best = dist[i];
                u = i;
            }
        }
        if (u < 0)
        {
            break;
        }
        if (u == endIndex)
        {
            break;
        }
        visited[u] = true;
        for (int v = 0; v < 24; ++v)
        {
            if ((nodeAdjacency[u] & (1 << v)) == 0 || visited[v])
            {
                continue;
            }
            double dx = nodes[v].x - nodes[u].x;
            double dy = nodes[v].y - nodes[u].y;
            double dz = nodes[v].z - nodes[u].z;
            double candidate = dist[u] + std::sqrt(dx * dx + dy * dy + dz * dz);
            if (candidate < dist[v])
            {
                dist[v] = candidate;
                previous[v] = u;
            }
        }
    }

    for (int at = endIndex; at != -1; at = previous[at])
    {
        path.push_back(at);
    }
    std::reverse(path.begin(), path.end());
    if (path.empty() || path.front() != startIndex)
    {
        path.clear();
        path.push_back(endIndex);
    }
    return path;
}

void EntityDragon::strafeAttackTarget()
{
    if (attackTarget == nullptr)
    {
        return;
    }
    int start = findClosestNode();
    int end = findClosestNode(attackTarget->posX, attackTarget->posY, attackTarget->posZ);
    currentPath = findPath(start, end);
    pathCursor = currentPath.size() > 1 ? 1 : 0;
    pathHasFinal = true;
    pathFinalX = attackTarget->posX;
    pathFinalZ = attackTarget->posZ;
    double dx = pathFinalX - posX;
    double dz = pathFinalZ - posZ;
    double horizontal = std::sqrt(dx * dx + dz * dz);
    double heightOffset = 0.4 + horizontal / 80.0 - 1.0;
    if (heightOffset > 10.0)
    {
        heightOffset = 10.0;
    }
    pathFinalY = attackTarget->boundingBox->minY + heightOffset;
    navigateToNextPathNode();
}

void EntityDragon::navigateToNextPathNode()
{
    // Select exactly one path node. The final perch/attack point is appended
    // only after every real node has been reached, so the dragon flies the
    // full approach instead of cutting directly to the terminal point.
    if (!currentPath.empty() && pathCursor < currentPath.size())
    {
        const int index = currentPath[pathCursor++];
        targetX = nodes[index].x;
        targetY = nodes[index].y + rand->nextFloat() * 20.0;
        targetZ = nodes[index].z;
    }
}

void EntityDragon::func_41006_aA()
{
    field_40163_ay = false;
    target = nullptr;
    initNodes();

    int action = getAction();
    if (action == SITTING_FLAMING || action == SITTING_SCANNING || action == SITTING_ATTACKING)
    {
        targetX = posX;
        targetY = posY;
        targetZ = posZ;
        return;
    }
    if (action == LANDING)
    {
        targetX = PERCH_CENTER_X;
        targetY = (double)getPerchY();
        targetZ = PERCH_CENTER_Z;
        return;
    }
    if (action == TAKEOFF)
    {
        targetX = 0.0;
        targetY = 110.0;
        targetZ = 0.0;
        return;
    }

    if (action == STRAFE_PLAYER)
    {
        if (attackTarget == nullptr)
        {
            currentPath.clear();
            pathCursor = 0;
            pathHasFinal = false;
            setAction(HOLDING_PATTERN, true);
            field_40163_ay = true;
            return;
        }
        if (!currentPath.empty() && pathCursor < currentPath.size())
        {
            navigateToNextPathNode();
            return;
        }
        if (pathHasFinal)
        {
            targetX = pathFinalX;
            targetY = pathFinalY;
            targetZ = pathFinalZ;
            pathHasFinal = false;
            pathCursor = currentPath.size() + 1;
            return;
        }
        if (!currentPath.empty())
        {
            // Console returns to the ring after a completed strafing run.
            currentPath.clear();
            pathCursor = 0;
            setAction(HOLDING_PATTERN, true);
            field_40163_ay = true;
            return;
        }
        strafeAttackTarget();
        return;
    }

    if (action == LANDING_APPROACH)
    {
        if (!currentPath.empty() && pathCursor < currentPath.size())
        {
            navigateToNextPathNode();
            return;
        }
        if (pathHasFinal)
        {
            targetX = pathFinalX;
            targetY = pathFinalY;
            targetZ = pathFinalZ;
            pathHasFinal = false;
            currentPath.clear();
            pathCursor = 0;
            setAction(LANDING, true);
            field_40163_ay = true;
            return;
        }

        int perchY = getPerchY();
        EntityPlayer* player = worldObj->getClosestPlayer(0.0, (double)perchY, 0.0, 128.0);
        double aimX = 1.0;
        double aimZ = 0.0;
        if (player != nullptr)
        {
            double ax = player->posX;
            double az = player->posZ;
            double len = std::sqrt(ax * ax + az * az);
            if (len > 0.001)
            {
                aimX = ax / len;
                aimZ = az / len;
            }
        }
        int start = findClosestNode();
        int end = findClosestNode(-aimX * 40.0, 105.0, -aimZ * 40.0);
        currentPath = findPath(start, end);
        pathCursor = currentPath.size() > 1 ? 1 : 0;
        pathHasFinal = true;
        pathFinalX = PERCH_CENTER_X;
        pathFinalY = (double)perchY;
        pathFinalZ = PERCH_CENTER_Z;
        navigateToNextPathNode();
        return;
    }

    // Holding pattern: finish the current node-by-node path before choosing
    // another action. Selecting a new node while the last one is still active
    // makes the dragon reverse direction at the same ring coordinate forever.
    if (!currentPath.empty() && pathCursor < currentPath.size())
    {
        navigateToNextPathNode();
        return;
    }

    currentPath.clear();
    pathCursor = 0;
    pathHasFinal = false;

    const double podiumY = (double)getPodiumY();
    EntityPlayer* nearEgg = worldObj->getClosestPlayer(0.0, podiumY, 0.0, 64.0);
    double playerToEggSq = nearEgg != nullptr ? nearEgg->getDistanceSq(0.0, podiumY, 0.0) : 64.0 * 64.0;
    const int landingChance = std::max(1, remainingCrystalsCount + 3);
    if (rand->nextInt(landingChance) == 0)
    {
        setAction(LANDING_APPROACH, true);
        field_40163_ay = true;
        return;
    }
    if (nearEgg != nullptr)
    {
        const int eggDistance = static_cast<int>(std::abs(playerToEggSq / 512.0));
        if (rand->nextInt(eggDistance + 2) == 0 || rand->nextInt(remainingCrystalsCount + 2) == 0)
        {
            attackTarget = nearEgg;
            setAction(STRAFE_PLAYER, true);
            field_40163_ay = true;
            return;
        }
    }
    attackTarget = nullptr;

    int current = findClosestNode();
    if (rand->nextInt(8) == 0)
    {
        holdingPatternClockwise = !holdingPatternClockwise;
        current += 6;
    }
    int nextTarget = current + (holdingPatternClockwise ? 1 : -1);
    if (remainingCrystalsCount <= 0)
    {
        nextTarget -= 12;
        nextTarget = ((nextTarget % 8) + 8) % 8;
        nextTarget += 12;
    }
    else
    {
        nextTarget %= 12;
        if (nextTarget < 0)
        {
            nextTarget += 12;
        }
    }
    currentPath = findPath(current, nextTarget);
    pathCursor = currentPath.size() > 1 ? 1 : 0;
    pathHasFinal = false;
    navigateToNextPathNode();
}

void EntityDragon::updatePerchRotation()
{
    // Only a valid perched attack target drives rotation.
    if (attackTarget == nullptr || !attackTarget->isEntityAlive())
    {
        return;
    }
    Entity* lookAt = attackTarget;

    float desired = 0.0f;
    if (lookAt != nullptr)
    {
        double dx = lookAt->posX - posX;
        double dz = lookAt->posZ - posZ;
        desired = static_cast<float>(180.0 - std::atan2(dx, dz) * 180.0 / 3.141592653589793);
    }
    float delta = desired - rotationYaw;
    while (delta < -180.0f)
    {
        delta += 360.0f;
    }
    while (delta >= 180.0f)
    {
        delta -= 360.0f;
    }
    if (delta > 6.0f)
    {
        delta = 6.0f;
    }
    if (delta < -6.0f)
    {
        delta = -6.0f;
    }
    rotationYaw += delta;
}

double EntityDragon::getHeadYOffset()
{
    const int action = getAction();
    if (action == SITTING_FLAMING || action == SITTING_SCANNING || action == SITTING_ATTACKING)
    {
        return -1.0;
    }

    double p0[3];
    double p5[3];
    func_40160_a(0, 1.0f, p0);
    func_40160_a(5, 1.0f, p5);
    return p0[1] - p5[1];
}

void EntityDragon::getHeadPosition(double out[3])
{
    double a5[3];
    double a10[3];
    func_40160_a(5, 1.0f, a5);
    func_40160_a(10, 1.0f, a10);
    const double tilt = (a5[1] - a10[1]) * 10.0 / 180.0 * 3.141592653589793;
    const double yaw = static_cast<double>(rotationYaw) * 0.017453292519943295 - static_cast<double>(randomYawVelocity) * 0.01;
    const double ccTilt = std::cos(tilt);
    out[0] = posX + std::sin(yaw) * 9.5 * ccTilt;
    out[1] = posY + getHeadYOffset() + std::sin(tilt) * 10.5;
    out[2] = posZ - std::cos(yaw) * 9.5 * ccTilt;
}

void EntityDragon::fireDragonFireball()
{
    if (worldObj->multiplayerWorld)
    {
        return;
    }

    const bool validStrafe = getAction() == STRAFE_PLAYER && attackTarget != nullptr && !attackTarget->isDead && attackTarget->isEntityAlive();
    if (!validStrafe || getDistanceSqToEntity(attackTarget) > 64.0 * 64.0 || !canEntityBeSeen(attackTarget))
    {
        if (fireballCharge > 0)
        {
            --fireballCharge;
        }
        return;
    }

    double dx = attackTarget->posX - posX;
    double dz = attackTarget->posZ - posZ;
    ++fireballCharge;
    double horizontal = std::sqrt(dx * dx + dz * dz);
    if (horizontal < 0.001)
    {
        return;
    }
    double yaw = (static_cast<double>(rotationYaw) * 3.141592653589793) / 180.0;
    double aimX = dx / horizontal;
    double aimZ = dz / horizontal;
    double dirX = std::sin(yaw);
    double dirZ = -std::cos(yaw);
    double dot = aimX * dirX + aimZ * dirZ;
    if (dot > 1.0)
    {
        dot = 1.0;
    }
    if (dot < -1.0)
    {
        dot = -1.0;
    }
    double angle = std::acos(dot) * 180.0 / 3.141592653589793 + 0.5;
    if (fireballCharge < 20 || angle >= 10.0)
    {
        return;
    }

    double head[3];
    if (dragonPartHead != nullptr && dragonPartHead->boundingBox != nullptr)
    {
        head[0] = (dragonPartHead->boundingBox->minX + dragonPartHead->boundingBox->maxX) / 2.0;
        head[1] = (dragonPartHead->boundingBox->minY + dragonPartHead->boundingBox->maxY) / 2.0;
        head[2] = (dragonPartHead->boundingBox->minZ + dragonPartHead->boundingBox->maxZ) / 2.0;
    }
    else
    {
        getHeadPosition(head);
    }
    double targetXPosition = attackTarget->posX;
    double targetYPosition = attackTarget->boundingBox->minY + attackTarget->height / 2.0;
    double targetZPosition = attackTarget->posZ;
    EntityDragonFireball* fireball = new EntityDragonFireball(worldObj, this, targetXPosition - head[0], targetYPosition - head[1], targetZPosition - head[2]);
    fireball->setPosition(head[0], head[1], head[2]);
    worldObj->spawnEntityInWorld(fireball);
    worldObj->playAuxSFXAtEntity(nullptr, 1008, static_cast<int>(posX), static_cast<int>(posY), static_cast<int>(posZ), 0);
    fireballCharge = 0;
    currentPath.clear();
    pathCursor = 0;
    pathHasFinal = false;
    attackTarget = nullptr;
    setAction(HOLDING_PATTERN, true);
    field_40163_ay = true;
}

float EntityDragon::func_40159_b(double d)
{
    for (; d >= 180.0; d -= 360.0)
    {
    }
    for (; d < -180.0; d += 360.0)
    {
    }
    return (float)d;
}

bool EntityDragon::func_40158_a(RevisionEngine::util::AxisAlignedBB* axisalignedbb)
{
    int i = RevisionEngine::util::MathHelper::floor_double(axisalignedbb->minX);
    int j = RevisionEngine::util::MathHelper::floor_double(axisalignedbb->minY);
    int k = RevisionEngine::util::MathHelper::floor_double(axisalignedbb->minZ);
    int l = RevisionEngine::util::MathHelper::floor_double(axisalignedbb->maxX);
    int i1 = RevisionEngine::util::MathHelper::floor_double(axisalignedbb->maxY);
    int j1 = RevisionEngine::util::MathHelper::floor_double(axisalignedbb->maxZ);
    bool flag = false;
    bool flag1 = false;
    for (int k1 = i; k1 <= l; k1++)
    {
        for (int l1 = j; l1 <= i1; l1++)
        {
            for (int i2 = k; i2 <= j1; i2++)
            {
                int j2 = worldObj->getBlockId(k1, l1, i2);
                if (j2 == 0)
                {
                    continue;
                }
                if (j2 == Block::obsidian->blockID || j2 == Block::whiteStone->blockID || j2 == Block::bedrock->blockID)
                {
                    flag = true;
                }
                else
                {
                    flag1 = true;
                    worldObj->setBlockWithNotify(k1, l1, i2, 0);
                }
            }
        }
    }

    if (flag1)
    {
        double d = axisalignedbb->minX + (axisalignedbb->maxX - axisalignedbb->minX) * (double)rand->nextFloat();
        double d1 = axisalignedbb->minY + (axisalignedbb->maxY - axisalignedbb->minY) * (double)rand->nextFloat();
        double d2 = axisalignedbb->minZ + (axisalignedbb->maxZ - axisalignedbb->minZ) * (double)rand->nextFloat();
        worldObj->spawnParticle("largeexplode", d, d1, d2, 0.0, 0.0, 0.0);
    }
    return flag;
}

bool EntityDragon::attackEntityFromPart(DragonPart* dragonpart, DamageSource* damagesource, int i)
{
    if (dragonpart != dragonPartHead)
    {
        i = i / 4 + 1;
    }
    float f = (rotationYaw * 3.141593f) / 180.0f;
    float f1 = RevisionEngine::util::MathHelper::sin(f);
    float f2 = RevisionEngine::util::MathHelper::cos(f);
    targetX = posX + (double)(f1 * 5.0f) + (double)((rand->nextFloat() - 0.5f) * 2.0f);
    targetY = posY + (double)(rand->nextFloat() * 3.0f) + 1.0;
    targetZ = (posZ - (double)(f2 * 5.0f)) + (double)((rand->nextFloat() - 0.5f) * 2.0f);
    target = nullptr;
    if (dynamic_cast<EntityPlayer*>(damagesource->getEntity()) != nullptr || damagesource == DamageSource::explosion)
    {
        int healthBefore = health;
        superAttackFrom(damagesource, i);

        // Damage always registers while the dragon is flying; it simply cannot
        // finish the dragon off until the perched/vulnerable phase.
        if (health <= 0 && !isVulnerable())
        {
            health = 1;
            currentPath.clear();
            pathCursor = 0;
            pathHasFinal = false;
            setAction(LANDING_APPROACH, true);
            field_40163_ay = true;
        }
        if (isVulnerable() && health > 0)
        {
            sittingDamageReceived += healthBefore - health;
            if (sittingDamageReceived > maxHealth / 4)
            {
                sittingDamageReceived = 0;
                setAction(TAKEOFF, true);
                attackTarget = nullptr;
            }
        }
    }
    return true;
}

void EntityDragon::onDeathUpdate()
{
    // Console keeps the dragon at one health if lethal damage arrives while
    // it is still flying; only the perched states allow the death sequence.
    if (!isVulnerable())
    {
        if (!worldObj->multiplayerWorld)
        {
            health = 1;
        }
        field_40178_aA = 0;
        return;
    }
    field_40178_aA++;
    if (field_40178_aA == 1)
    {
        worldObj->playSoundAtEntity(this, "mob.enderdragon.end", 5.0f, 1.0f);
    }
    if (field_40178_aA >= 180 && field_40178_aA <= 200)
    {
        float f = (rand->nextFloat() - 0.5f) * 8.0f;
        float f1 = (rand->nextFloat() - 0.5f) * 4.0f;
        float f2 = (rand->nextFloat() - 0.5f) * 8.0f;
        worldObj->spawnParticle("hugeexplosion", posX + (double)f, posY + 2.0 + (double)f1, posZ + (double)f2, 0.0, 0.0, 0.0);
    }
    if (!BetaContent::isBetaWorld(worldObj) && !worldObj->multiplayerWorld && field_40178_aA > 150 && field_40178_aA % 5 == 0)
    {
        for (int i = 1000; i > 0;)
        {
            int k = EntityXPOrb::getXPSplit(i);
            i -= k;
            worldObj->spawnEntityInWorld(new EntityXPOrb(worldObj, posX, posY, posZ, k));
        }
    }
    moveEntity(0.0, 0.10000000149011612, 0.0);
    renderYawOffset = rotationYaw += 20.0f;
    if (field_40178_aA == 200)
    {
        for (int j = BetaContent::isBetaWorld(worldObj) ? 0 : 10000; j > 0;)
        {
            int l = EntityXPOrb::getXPSplit(j);
            j -= l;
            worldObj->spawnEntityInWorld(new EntityXPOrb(worldObj, posX, posY, posZ, l));
        }

        int i1 = (5 + rand->nextInt(2) * 2) - 1;
        int j1 = (5 + rand->nextInt(2) * 2) - 1;
        if (rand->nextInt(2) == 0)
        {
            i1 = 0;
        }
        else
        {
            j1 = 0;
        }
        func_41012_a(0, 0);
        onEntityDeath();
        setEntityDead();
    }
}

void EntityDragon::func_41012_a(int i, int j)
{
    int k = worldObj->worldHeight / 2;
    BlockEndPortal::bossDefeated = true;
    int l = 4;
    for (int i1 = k - 1; i1 <= k + 32; i1++)
    {
        for (int j1 = i - l; j1 <= i + l; j1++)
        {
            for (int k1 = j - l; k1 <= j + l; k1++)
            {
                double d = j1 - i;
                double d1 = k1 - j;
                double d2 = RevisionEngine::util::MathHelper::sqrt_double(d * d + d1 * d1);
                if (d2 > (double)l - 0.5)
                {
                    continue;
                }
                if (i1 < k)
                {
                    if (d2 <= (double)(l - 1) - 0.5)
                    {
                        worldObj->setBlockWithNotify(j1, i1, k1, Block::bedrock->blockID);
                    }
                    continue;
                }
                if (i1 > k)
                {
                    worldObj->setBlockWithNotify(j1, i1, k1, 0);
                    continue;
                }
                if (d2 > (double)(l - 1) - 0.5)
                {
                    worldObj->setBlockWithNotify(j1, i1, k1, Block::bedrock->blockID);
                }
                else
                {
                    worldObj->setBlockWithNotify(j1, i1, k1, Block::endPortal->blockID);
                }
            }
        }
    }
    worldObj->setBlockWithNotify(i, k + 0, j, Block::bedrock->blockID);
    worldObj->setBlockWithNotify(i, k + 1, j, Block::bedrock->blockID);
    worldObj->setBlockWithNotify(i, k + 2, j, Block::bedrock->blockID);
    worldObj->setBlockWithNotify(i - 1, k + 2, j, Block::torchWood->blockID);
    worldObj->setBlockWithNotify(i + 1, k + 2, j, Block::torchWood->blockID);
    worldObj->setBlockWithNotify(i, k + 2, j - 1, Block::torchWood->blockID);
    worldObj->setBlockWithNotify(i, k + 2, j + 1, Block::torchWood->blockID);
    worldObj->setBlockWithNotify(i, k + 3, j, Block::bedrock->blockID);
    worldObj->setBlockWithNotify(i, k + 4, j, Block::dragonEgg->blockID);
    BlockEndPortal::bossDefeated = false;
}

void EntityDragon::despawnEntity()
{
}

Entity** EntityDragon::getParts()
{
    return reinterpret_cast<Entity**>(dragonPartArray);
}

bool EntityDragon::canBeCollidedWith()
{
    return false;
}

int EntityDragon::func_41010_ax()
{
    return dataWatcher->getWatchableObjectInt(16);
}


int EntityDragon::getPodiumY() const
{
    return worldObj->worldHeight / 2;
}

int EntityDragon::getPerchY() const
{
    return std::max(worldObj->seaLevel + 5, worldObj->getTopSolidOrLiquidBlock(0, 0));
}

int EntityDragon::getAction()
{
    return dataWatcher->getWatchableObjectInt(17);
}

bool EntityDragon::setAction(int action, bool force)
{
    if (action < HOLDING_PATTERN || action > SITTING_ATTACKING)
    {
        return false;
    }
    if (force || getAction() == action)
    {
        dataWatcher->updateObject(17, static_cast<std::int32_t>(action));
        return true;
    }
    bool valid = false;
    switch (getAction())
    {
    case HOLDING_PATTERN: valid = action == STRAFE_PLAYER || action == LANDING_APPROACH; break;
    case STRAFE_PLAYER: valid = action == HOLDING_PATTERN || action == LANDING_APPROACH; break;
    case LANDING_APPROACH: valid = action == LANDING; break;
    case LANDING: valid = action == SITTING_FLAMING || action == SITTING_SCANNING; break;
    case TAKEOFF: valid = action == HOLDING_PATTERN; break;
    case SITTING_FLAMING: valid = action == SITTING_SCANNING || action == SITTING_ATTACKING || action == TAKEOFF; break;
    case SITTING_SCANNING: valid = action == SITTING_FLAMING || action == SITTING_ATTACKING || action == TAKEOFF; break;
    case SITTING_ATTACKING: valid = action == SITTING_FLAMING || action == SITTING_SCANNING || action == TAKEOFF; break;
    }
    if (valid)
    {
        dataWatcher->updateObject(17, static_cast<std::int32_t>(action));
    }
    return valid;
}

bool EntityDragon::isVulnerable()
{
    int action = getAction();
    return action == SITTING_FLAMING || action == SITTING_SCANNING || action == SITTING_ATTACKING;
}

void EntityDragon::updateDragonAction()
{
    int action = getAction();
    EntityPlayer* nearest = worldObj->getClosestPlayerToEntity(this, 64.0);
    double podiumY = (double)getPodiumY();
    double podiumDistSq = posX * posX + (posY - podiumY) * (posY - podiumY) + posZ * posZ;

    switch (action)
    {
    case HOLDING_PATTERN:
        break;
    case STRAFE_PLAYER:
        if (attackTarget == nullptr || attackTarget->isDead || !attackTarget->isEntityAlive())
        {
            attackTarget = nullptr;
            currentPath.clear();
            pathCursor = 0;
            pathHasFinal = false;
            setAction(HOLDING_PATTERN, true);
            field_40163_ay = true;
        }
        break;
    case LANDING_APPROACH:
        break;
    case TAKEOFF:
        if (podiumDistSq > 100.0)
        {
            currentPath.clear();
            pathCursor = 0;
            pathHasFinal = false;
            setAction(HOLDING_PATTERN, true);
            field_40163_ay = true;
        }
        break;
    case SITTING_SCANNING:
        ++actionTicks;
        attackTarget = nullptr;
        if (nearest != nullptr && getDistanceSqToEntity(nearest) <= 400.0 && std::abs(nearest->posY - posY) <= 10.0)
        {
            attackTarget = nearest;
        }
        if (attackTarget != nullptr && actionTicks > 25)
        {
            setAction(SITTING_ATTACKING, true);
            actionTicks = 40;
        }
        else if (actionTicks >= 100)
        {
            attackTarget = nullptr;
            setAction(TAKEOFF, true);
            field_40163_ay = true;
        }
        break;
    case SITTING_ATTACKING:
        if (--actionTicks <= 0)
        {
            ++flameAttacks;
            setAction(SITTING_FLAMING, true);
            actionTicks = 60;
            attackTarget = nearest;
        }
        break;
    case SITTING_FLAMING:
        if (--actionTicks <= 0)
        {
            if (flameAttacks >= 4)
            {
                attackTarget = nullptr;
                setAction(TAKEOFF, true);
                field_40163_ay = true;
            }
            else
            {
                setAction(SITTING_SCANNING, true);
                actionTicks = 0;
            }
        }
        break;
    case LANDING:
    {
        const double landingY = (double)getPerchY();
        targetX = PERCH_CENTER_X;
        targetY = landingY;
        targetZ = PERCH_CENTER_Z;
        const double dx = posX - PERCH_CENTER_X;
        const double dy = posY - landingY;
        const double dz = posZ - PERCH_CENTER_Z;
        if (dx * dx + dy * dy + dz * dz > 1.0)
        {
            break;
        }
        setLocationAndAngles(PERCH_CENTER_X, landingY, PERCH_CENTER_Z, rotationYaw, rotationPitch);
        motionX = motionY = motionZ = 0.0;
        setAction(SITTING_SCANNING, true);
        actionTicks = 0;
        flameAttacks = 0;
        sittingDamageReceived = 0;
        field_40163_ay = true;
        break;
    }
    }

    // Keep every seated state exactly over the podium. This also repairs a
    // dragon loaded from a save in an older, off-centered perched position.
    if (isVulnerable())
    {
        setLocationAndAngles(PERCH_CENTER_X, (double)getPerchY(), PERCH_CENTER_Z, rotationYaw, rotationPitch);
        motionX = motionY = motionZ = 0.0;
    }

    fireDragonFireball();
}

void EntityDragon::spawnBreathParticles()
{
    const int action = getAction();
    const bool landing = action == LANDING;
    double head[3];
    if (dragonPartHead != nullptr && dragonPartHead->boundingBox != nullptr)
    {
        head[0] = (dragonPartHead->boundingBox->minX + dragonPartHead->boundingBox->maxX) / 2.0;
        head[1] = (dragonPartHead->boundingBox->minY + dragonPartHead->boundingBox->maxY) / 2.0;
        head[2] = (dragonPartHead->boundingBox->minZ + dragonPartHead->boundingBox->maxZ) / 2.0;
    }
    else
    {
        getHeadPosition(head);
    }
    double pitch = rotationPitch;
    if (landing)
    {
        const double perchY = (double)getPerchY();
        const double dx = posX - PERCH_CENTER_X;
        const double dy = posY - perchY;
        const double dz = posZ - PERCH_CENTER_Z;
        double distance = std::sqrt(dx * dx + dy * dy + dz * dz) / 4.0;
        if (distance < 1.0)
        {
            distance = 1.0;
        }
        pitch = -(6.0 / distance) * 1.5 * 5.0;
    }
    else
    {
        pitch = -6.0 * 1.5 * 5.0;
    }

    const double yawRadians = -static_cast<double>(rotationYaw) * 0.01745329 - 3.141593;
    const double pitchRadians = -pitch * 0.01745329;
    const double horizontal = -std::cos(pitchRadians);
    RevisionEngine::util::Vec3D* direction = RevisionEngine::util::Vec3D::createVector( std::sin(yawRadians) * horizontal, std::sin(pitchRadians), std::cos(yawRadians) * horizontal)->normalize();
    direction->rotateAroundY(-3.1415927f / 4.0f);

    for (int i = 0; i < 8; ++i)
    {
        if (landing)
        {
            const double px = head[0] + (rand->nextBoolean() ? 1.0 : -1.0) * rand->nextFloat() / 2.0;
            const double py = head[1] + (rand->nextBoolean() ? 1.0 : -1.0) * rand->nextFloat() / 2.0;
            const double pz = head[2] + (rand->nextBoolean() ? 1.0 : -1.0) * rand->nextFloat() / 2.0;
            worldObj->spawnParticle("dragonbreath", px, py, pz,
                -direction->xCoord * 0.08 + motionX,
                -direction->yCoord * 0.3 + motionY,
                -direction->zCoord * 0.08 + motionZ);
        }
        else
        {
            for (int j = 0; j < 6; ++j)
            {
                const double px = head[0] + (rand->nextBoolean() ? 1.0 : -1.0) * rand->nextFloat() / 2.0;
                const double py = head[1] + (rand->nextBoolean() ? 1.0 : -1.0) * rand->nextFloat() / 2.0;
                const double pz = head[2] + (rand->nextBoolean() ? 1.0 : -1.0) * rand->nextFloat() / 2.0;
                worldObj->spawnParticle("dragonbreath", px, py, pz, -direction->xCoord * 0.08 * j, -direction->yCoord * 0.6, -direction->zCoord * 0.08 * j);
            }
        }
        direction->rotateAroundY(3.1415927f / 16.0f);
    }
}

void EntityDragon::damageBreathTargets()
{
    // Console acid volume is anchored ahead of the perched head and reaches
    // far downward, so players standing beneath the dragon are hit as well.
    double head[3];
    getHeadPosition(head);
    RevisionEngine::util::AxisAlignedBB area(head[0] - 5.0, head[1] - 17.0, head[2] - 5.0, head[0] + 5.0, head[1] + 4.0, head[2] + 5.0);
    std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(this, &area);
    for (Entity* e : list)
    {
        if (e == nullptr || e == this)
        {
            continue;
        }
        EntityLiving* living = dynamic_cast<EntityLiving*>(e);
        if (living == nullptr || dynamic_cast<EntityDragonBase*>(e) != nullptr)
        {
            continue;
        }
        living->attackEntityFrom(DamageSource::dragonbreath, 2);
    }
}

void EntityDragon::handleCrystalDestroyed(DamageSource* source)
{
    // The crystal count is a fixed area around the central podium.
    // Expanding the dragon's own box misses pillars while the dragon is away from center.
    RevisionEngine::util::AxisAlignedBB area(-48.0, 44.0, -48.0, 49.0, 125.0, 49.0);
    std::vector<Entity*>& crystals = worldObj->getEntitiesWithinAABB<EntityEnderCrystal>(&area);
    remainingCrystalsCount = static_cast<int>(crystals.size()) - 1;
    if (remainingCrystalsCount < 0)
    {
        remainingCrystalsCount = 0;
    }
    currentPath.clear();
    pathCursor = 0;
    pathHasFinal = false;
    field_40163_ay = true;
    if (remainingCrystalsCount % 2 == 0)
    {
        setAction(LANDING_APPROACH, true);
        actionTicks = 0;
    }
    else if (source != nullptr)
    {
        EntityPlayer* player = dynamic_cast<EntityPlayer*>(source->getEntity());
        if (player != nullptr)
        {
            attackTarget = player;
            setAction(STRAFE_PLAYER, true);
        }
    }
}

std::string EntityDragon::getHurtSound()
{
    return "mob.enderdragon.hit";
}

} // namespace RevisionEngine

