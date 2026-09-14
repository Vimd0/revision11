#include "entity/EntityDragon.h"

#include "block/Block.h"
#include "block/BlockEndPortal.h"
#include "entity/DamageSource.h"
#include "entity/DataWatcher.h"
#include "entity/DragonPart.h"
#include "entity/EntityEnderCrystal.h"
#include "entity/EntityLiving.h"
#include "entity/EntityPlayer.h"
#include "entity/EntityXPOrb.h"
#include "world/World.h"
#include "util/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "util/Vec3D.h"

#include <cmath>
#include <vector>

namespace RevisionEngine
{

EntityDragon::EntityDragon(World* world) : EntityDragonBase(world), targetX(0.0), targetY(0.0), targetZ(0.0), field_40164_e(-1), field_40173_aw(0.0f), field_40172_ax(0.0f), field_40163_ay(false), field_40161_az(false), field_40178_aA(0), healingEnderCrystal(nullptr), target(nullptr)
{
    for (int i = 0; i < 64; i++)
    {
        field_40162_d[i][0] = 0.0;
        field_40162_d[i][1] = 0.0;
        field_40162_d[i][2] = 0.0;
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
    dragonPartArray[1] = dragonPartBody = new DragonPart(this, "body", 8.0f, 8.0f);
    dragonPartArray[2] = field_40170_ar = new DragonPart(this, "tail", 4.0f, 4.0f);
    dragonPartArray[3] = field_40169_as = new DragonPart(this, "tail", 4.0f, 4.0f);
    dragonPartArray[4] = field_40168_at = new DragonPart(this, "tail", 4.0f, 4.0f);
    dragonPartArray[5] = field_40175_au = new DragonPart(this, "wing", 4.0f, 4.0f);
    dragonPartArray[6] = field_40174_av = new DragonPart(this, "wing", 4.0f, 4.0f);
    dragonPartArray[7] = nullptr;
    experienceValue = 12000;
}

const std::string EntityDragon::getEntityString()
{
    return "EnderDragon"; // Jean
}

void EntityDragon::entityInit()
{
    EntityDragonBase::entityInit();
    dataWatcher->addObject(16, static_cast<std::int32_t>(maxHealth));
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
    func_41011_ay();
    float f1 = 0.2f / (RevisionEngine::util::MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ) * 10.0f + 1.0f);
    f1 *= static_cast<float>(std::pow(2.0, motionY));
    if (field_40161_az)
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
            targetX += rand->nextGaussian() * 2.0;
            targetZ += rand->nextGaussian() * 2.0;
        }
        if (field_40163_ay || d7 < 100.0 || d7 > 22500.0 || isCollidedHorizontally || isCollidedVertically)
        {
            func_41006_aA();
        }
        d3 /= RevisionEngine::util::MathHelper::sqrt_double(d1 * d1 + d5 * d5);
        float f10 = 0.6f;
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
    renderYawOffset = rotationYaw;
    dragonPartHead->width = dragonPartHead->height = 3.0f;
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
    float f6 = -RevisionEngine::util::MathHelper::sin(f3);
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
    }
    double ad[3];
    double ad1[3];
    func_40160_a(5, 1.0f, ad);
    func_40160_a(0, 1.0f, ad1);
    float f11 = RevisionEngine::util::MathHelper::sin((rotationYaw * 3.141593f) / 180.0f - randomYawVelocity * 0.01f);
    float f12 = RevisionEngine::util::MathHelper::cos((rotationYaw * 3.141593f) / 180.0f - randomYawVelocity * 0.01f);
    dragonPartHead->onUpdate();
    dragonPartHead->setLocationAndAngles(posX + (double)(f11 * 5.5f * f5), posY + (ad1[1] - ad[1]) * 1.0 + (double)(f6 * 5.5f), posZ - (double)(f12 * 5.5f * f5), 0.0f, 0.0f);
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

    if (!worldObj->multiplayerWorld)
    {
        field_40161_az = func_40158_a(dragonPartHead->boundingBox) | func_40158_a(dragonPartBody->boundingBox);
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

void EntityDragon::func_41006_aA()
{
    field_40163_ay = false;
    if (rand->nextInt(2) == 0 && worldObj->playerEntities.size() > 0)
    {
        target = worldObj->playerEntities[rand->nextInt(static_cast<int>(worldObj->playerEntities.size()))];
    }
    else
    {
        bool flag = false;
        do
        {
            targetX = 0.0;
            targetY = 70.0f + rand->nextFloat() * 50.0f;
            targetZ = 0.0;
            targetX += rand->nextFloat() * 120.0f - 60.0f;
            targetZ += rand->nextFloat() * 120.0f - 60.0f;
            double d = posX - targetX;
            double d1 = posY - targetY;
            double d2 = posZ - targetZ;
            flag = d * d + d1 * d1 + d2 * d2 > 100.0;
        } while (!flag);
        target = nullptr;
    }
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
    if ((dynamic_cast<EntityPlayer*>(damagesource->getEntity()) != nullptr) || damagesource == DamageSource::explosion)
    {
        superAttackFrom(damagesource, i);
    }
    return true;
}

void EntityDragon::onDeathUpdate()
{
    field_40178_aA++;
    if (field_40178_aA >= 180 && field_40178_aA <= 200)
    {
        float f = (rand->nextFloat() - 0.5f) * 8.0f;
        float f1 = (rand->nextFloat() - 0.5f) * 4.0f;
        float f2 = (rand->nextFloat() - 0.5f) * 8.0f;
        worldObj->spawnParticle("hugeexplosion", posX + (double)f, posY + 2.0 + (double)f1, posZ + (double)f2, 0.0, 0.0, 0.0);
    }
    if (!worldObj->multiplayerWorld && field_40178_aA > 150 && field_40178_aA % 5 == 0)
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
        for (int j = 10000; j > 0;)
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
        func_41012_a(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(posZ));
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

} // namespace RevisionEngine

