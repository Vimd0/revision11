#include "world/entity/projectile/EntityEnderEye.h"

#include "nbt/NBTTagCompound.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"

#include <cmath>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

EntityEnderEye::EntityEnderEye(World* world) : Entity(world), field_40096_a(0), despawnTimer(0), shatterOrDrop(false)
{
    setSize(0.25f, 0.25f);
}

EntityEnderEye::EntityEnderEye(World* world, double d, double d1, double d2) : Entity(world), field_40096_a(0), despawnTimer(0), shatterOrDrop(false)
{
    setSize(0.25f, 0.25f);
    setPosition(d, d1, d2);
    yOffset = 0.0f;
}

const std::string EntityEnderEye::getEntityString()
{
    return "EyeOfEnderSignal";
}

bool EntityEnderEye::isInRangeToRenderDist(double d)
{
    double d1 = boundingBox->getAverageEdgeLength() * 4.0;
    d1 *= 64.0;
    return d < d1 * d1;
}

void EntityEnderEye::func_40090_a(double d, int i, double d1)
{
    double d2 = d - posX;
    double d3 = d1 - posZ;
    float f = MathHelper::sqrt_double(d2 * d2 + d3 * d3);
    if (f > 12.0f)
    {
        field_40094_b = posX + (d2 / static_cast<double>(f)) * 12.0;
        field_40091_d = posZ + (d3 / static_cast<double>(f)) * 12.0;
        field_40095_c = posY + 8.0;
    }
    else
    {
        field_40094_b = d;
        field_40095_c = i;
        field_40091_d = d1;
    }
    despawnTimer = 0;
    shatterOrDrop = rand->nextInt(5) > 0;
}

void EntityEnderEye::setVelocity(double d, double d1, double d2)
{
    motionX = d;
    motionY = d1;
    motionZ = d2;
    if (prevRotationPitch == 0.0f && prevRotationYaw == 0.0f)
    {
        float f = MathHelper::sqrt_double(d * d + d2 * d2);
        prevRotationYaw = rotationYaw = static_cast<float>((std::atan2(d, d2) * 180.0) / 3.1415927410125732);
        prevRotationPitch = rotationPitch = static_cast<float>((std::atan2(d1, static_cast<double>(f)) * 180.0) / 3.1415927410125732);
    }
}

void EntityEnderEye::onUpdate()
{
    lastTickPosX = posX;
    lastTickPosY = posY;
    lastTickPosZ = posZ;
    Entity::onUpdate();
    posX += motionX;
    posY += motionY;
    posZ += motionZ;
    float f = MathHelper::sqrt_double(motionX * motionX + motionZ * motionZ);
    rotationYaw = static_cast<float>((std::atan2(motionX, motionZ) * 180.0) / 3.1415927410125732);
    for (rotationPitch = static_cast<float>((std::atan2(motionY, static_cast<double>(f)) * 180.0) / 3.1415927410125732); rotationPitch - prevRotationPitch < -180.0f; prevRotationPitch -= 360.0f)
    {
    }
    for (; rotationPitch - prevRotationPitch >= 180.0f; prevRotationPitch += 360.0f)
    {
    }
    for (; rotationYaw - prevRotationYaw < -180.0f; prevRotationYaw -= 360.0f)
    {
    }
    for (; rotationYaw - prevRotationYaw >= 180.0f; prevRotationYaw += 360.0f)
    {
    }
    rotationPitch = prevRotationPitch + (rotationPitch - prevRotationPitch) * 0.2f;
    rotationYaw = prevRotationYaw + (rotationYaw - prevRotationYaw) * 0.2f;
    if (!worldObj->multiplayerWorld)
    {
        double d = field_40094_b - posX;
        double d1 = field_40091_d - posZ;
        float f2 = static_cast<float>(std::sqrt(d * d + d1 * d1));
        float f3 = static_cast<float>(std::atan2(d1, d));
        double d2 = static_cast<double>(f) + static_cast<double>(f2 - f) * 0.0025000000000000001;
        if (f2 < 1.0f)
        {
            d2 *= 0.80000000000000004;
            motionY *= 0.80000000000000004;
        }
        motionX = std::cos(f3) * d2;
        motionZ = std::sin(f3) * d2;
        if (posY < field_40095_c)
        {
            motionY = motionY + (1.0 - motionY) * 0.014999999664723873;
        }
        else
        {
            motionY = motionY + (-1.0 - motionY) * 0.014999999664723873;
        }
    }
    float f1 = 0.25f;
    if (isInWater())
    {
        for (int i = 0; i < 4; i++)
        {
            worldObj->spawnParticle("bubble", posX - motionX * static_cast<double>(f1), posY - motionY * static_cast<double>(f1), posZ - motionZ * static_cast<double>(f1), motionX, motionY, motionZ);
        }
    }
    else
    {
        worldObj->spawnParticle("portal", (posX - motionX * static_cast<double>(f1)) + rand->nextDouble() * 0.59999999999999998 - 0.29999999999999999, posY - motionY * static_cast<double>(f1) - 0.5, (posZ - motionZ * static_cast<double>(f1)) + rand->nextDouble() * 0.59999999999999998 - 0.29999999999999999, motionX, motionY, motionZ);
    }
    if (!worldObj->multiplayerWorld)
    {
        setPosition(posX, posY, posZ);
        despawnTimer++;
        if (despawnTimer > 80 && !worldObj->multiplayerWorld)
        {
            setEntityDead();
            if (shatterOrDrop)
            {
                worldObj->spawnEntityInWorld(new EntityItem(worldObj, posX, posY, posZ, new ItemStack(Item::eyeOfEnder)));
            }
            else
            {
                worldObj->playAuxSFX(2003, static_cast<int>(std::lround(posX)), static_cast<int>(std::lround(posY)), static_cast<int>(std::lround(posZ)), 0);
            }
        }
    }
}

void EntityEnderEye::writeEntityToNBT(nbt::NBTTagCompound*)
{
}

void EntityEnderEye::readEntityFromNBT(nbt::NBTTagCompound*)
{
}

void EntityEnderEye::onCollideWithPlayer(EntityPlayer*)
{
}

float EntityEnderEye::getShadowSize()
{
    return 0.0f;
}

float EntityEnderEye::getEntityBrightness(float)
{
    return 1.0f;
}

int EntityEnderEye::getEntityBrightnessForRender(float)
{
    return 0xf000f0;
}

void EntityEnderEye::entityInit()
{
}

} // namespace RevisionEngine

