#include "world/entity/animal/EntitySquid.h"

#include "world/entity/Entity.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cmath>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntitySquid::EntitySquid(World* world) : EntityWaterMob(world), prevSquishPitch(0.0f), squishPitch(0.0f), prevSquishYaw(0.0f), squishYaw(0.0f), tentacleAngle(0.0f), lastTentacleAngle(0.0f), squidTimer(0.0f), prevSquidTimer(0.0f), randomMotionSpeed(0.0f), field_21080_l(0.0f), field_21079_m(0.0f), randomMotionVecX(0.0f), randomMotionVecY(0.0f), randomMotionVecZ(0.0f)
{
    entityInit();
    texture = "/mob/squid.png";
    setSize(0.95f, 0.95f);
    field_21080_l = (1.0f / (rand->nextFloat() + 1.0f)) * 0.2f;
    setEntityHealth(getMaxHealth());
}

const std::string EntitySquid::getEntityString()
{
    return "Squid";
}

int EntitySquid::getMaxHealth()
{
    return 10;
}

void EntitySquid::entityInit()
{
    EntityLiving::entityInit();
}

void EntitySquid::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityWaterMob::writeEntityToNBT(nbttagcompound);
}

void EntitySquid::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityWaterMob::readEntityFromNBT(nbttagcompound);
}

std::string EntitySquid::getLivingSound()
{
    return "";
}

std::string EntitySquid::getHurtSound()
{
    return "";
}

std::string EntitySquid::getDeathSound()
{
    return "";
}

float EntitySquid::getSoundVolume()
{
    return 0.4f;
}

int EntitySquid::getDropItemId()
{
    return 0;
}

void EntitySquid::dropFewItems(bool flag, int i)
{
    (void)flag;
    int j = BetaContent::isBetaWorld(worldObj) ? rand->nextInt(3) + 1 : rand->nextInt(3 + i) + 1;
    for (int k = 0; k < j; k++)
    {
        entityDropItem(new ItemStack(Item::dyePowder->shiftedIndex, 1, 0), 0.0f);
    }
}

bool EntitySquid::interact(EntityPlayer* entityplayer)
{
    return Entity::interact(entityplayer);
}

bool EntitySquid::isInWater()
{
    return worldObj->handleMaterialAcceleration(boundingBox->expand(0.0, -0.60000002384185791, 0.0), Material::water, this);
}

void EntitySquid::onLivingUpdate()
{
    EntityLiving::onLivingUpdate();
    prevSquishPitch = squishPitch;
    prevSquishYaw = squishYaw;
    prevSquidTimer = squidTimer;
    lastTentacleAngle = tentacleAngle;
    squidTimer += field_21080_l;
    if (squidTimer > 6.283185f)
    {
        squidTimer -= 6.283185f;
        if (rand->nextInt(10) == 0)
        {
            field_21080_l = (1.0f / (rand->nextFloat() + 1.0f)) * 0.2f;
        }
    }
    if (isInWater())
    {
        if (squidTimer < 3.141593f)
        {
            float f = squidTimer / 3.141593f;
            tentacleAngle = MathHelper::sin(f * f * 3.141593f) * 3.141593f * 0.25f;
            if ((double)f > 0.75)
            {
                randomMotionSpeed = 1.0f;
                field_21079_m = 1.0f;
            }
            else
            {
                field_21079_m = field_21079_m * 0.8f;
            }
        }
        else
        {
            tentacleAngle = 0.0f;
            randomMotionSpeed = randomMotionSpeed * 0.9f;
            field_21079_m = field_21079_m * 0.99f;
        }
        if (!worldObj->multiplayerWorld)
        {
            motionX = randomMotionVecX * randomMotionSpeed;
            motionY = randomMotionVecY * randomMotionSpeed;
            motionZ = randomMotionVecZ * randomMotionSpeed;
        }
        float f1 = MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ);
        renderYawOffset += ((-(float)std::atan2(motionX, motionZ) * 180.0f) / 3.141593f - renderYawOffset) * 0.1f;
        rotationYaw = renderYawOffset;
        squishYaw = squishYaw + 3.141593f * field_21079_m * 1.5f;
        squishPitch += ((-(float)std::atan2(f1, motionY) * 180.0f) / 3.141593f - squishPitch) * 0.1f;
    }
    else
    {
        tentacleAngle = MathHelper::abs(MathHelper::sin(squidTimer)) * 3.141593f * 0.25f;
        if (!worldObj->multiplayerWorld)
        {
            motionX = 0.0;
            motionY -= 0.080000000000000002;
            motionY *= 0.98000001907348633;
            motionZ = 0.0;
        }
        squishPitch += static_cast<float>((double)(-90.0f - squishPitch) * 0.02);
    }
}

void EntitySquid::moveEntityWithHeading(float f, float f1)
{
    (void)f;
    (void)f1;
    moveEntity(motionX, motionY, motionZ);
}

void EntitySquid::updateEntityActionState()
{
    entityAge++;
    if (entityAge > 100)
    {
        randomMotionVecX = randomMotionVecY = randomMotionVecZ = 0.0f;
    }
    else if (rand->nextInt(50) == 0 || !isInWater() || (randomMotionVecX == 0.0f && randomMotionVecY == 0.0f && randomMotionVecZ == 0.0f))
    {
        float f = rand->nextFloat() * 3.141593f * 2.0f;
        randomMotionVecX = MathHelper::cos(f) * 0.2f;
        randomMotionVecY = -0.1f + rand->nextFloat() * 0.2f;
        randomMotionVecZ = MathHelper::sin(f) * 0.2f;
    }
    despawnEntity();
}

bool EntitySquid::getCanSpawnHere()
{
    return posY > 45.0 && posY < (double)worldObj->seaLevel && EntityWaterMob::getCanSpawnHere();
}

} // namespace RevisionEngine

