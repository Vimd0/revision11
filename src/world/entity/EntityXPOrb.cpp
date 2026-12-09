#include "world/entity/EntityXPOrb.h"

#include "nbt/NBTTagCompound.h"
#include "world/level/block/Block.h"
#include "world/entity/DamageSource.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "world/level/levelgen/BetaContent.h"
#include "world/level/levelgen/PocketContent.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cmath>

namespace RevisionEngine
{

EntityXPOrb::EntityXPOrb(World* world, double d, double d1, double d2, int i) : Entity(world)
{
    xpOrbAge = 0;
    unusedPickupCooldown = 0;
    xpOrbHealth = 5;
    entityInit();
    setSize(0.5f, 0.5f);
    yOffset = height / 2.0f;
    setPosition(d, d1, d2);
    rotationYaw = (float)(rand->nextDouble() * 360.0);
    motionX = (float)(rand->nextDouble() * 0.20000000298023224 - 0.10000000149011612) * 2.0f;
    motionY = (float)(rand->nextDouble() * 0.20000000000000001) * 2.0f;
    motionZ = (float)(rand->nextDouble() * 0.20000000298023224 - 0.10000000149011612) * 2.0f;
    xpColor = 0;
    xpValue = i;
}

EntityXPOrb::EntityXPOrb(World* world) : Entity(world)
{
    xpOrbAge = 0;
    unusedPickupCooldown = 0;
    xpOrbHealth = 5;
    entityInit();
    setSize(0.25f, 0.25f);
    yOffset = height / 2.0f;
    xpColor = 0;
    xpValue = 0;
}

const std::string EntityXPOrb::getEntityString()
{
    return "XPOrb";
}

bool EntityXPOrb::canTriggerWalking()
{
    return false;
}

void EntityXPOrb::entityInit()
{
}

int EntityXPOrb::getEntityBrightnessForRender(float f)
{
    float f1 = 0.5f;
    if (f1 < 0.0f)
    {
        f1 = 0.0f;
    }
    if (f1 > 1.0f)
    {
        f1 = 1.0f;
    }
    int i = Entity::getEntityBrightnessForRender(f);
    int j = i & 0xff;
    int k = i >> 16 & 0xff;
    j += (int)(f1 * 15.0f * 16.0f);
    if (j > 240)
    {
        j = 240;
    }
    return j | k << 16;
}

void EntityXPOrb::onUpdate()
{
    Entity::onUpdate();
    if (unusedPickupCooldown > 0)
    {
        unusedPickupCooldown--;
    }
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    motionY -= 0.029999999329447746;
    if (worldObj->getBlockMaterial(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(posY), RevisionEngine::util::MathHelper::floor_double(posZ)) == Material::lava)
    {
        motionY = 0.20000000298023224;
        motionX = (rand->nextFloat() - rand->nextFloat()) * 0.2f;
        motionZ = (rand->nextFloat() - rand->nextFloat()) * 0.2f;
        worldObj->playSoundAtEntity(this, "random.fizz", 0.4f, 2.0f + rand->nextFloat() * 0.4f);
    }
    pushOutOfBlocks(posX, (boundingBox->minY + boundingBox->maxY) / 2.0, posZ);
    double d = 8.0;
    EntityPlayer* entityplayer = worldObj->getClosestPlayerToEntity(this, d);
    if (entityplayer != nullptr)
    {
        double d1 = (entityplayer->posX - posX) / d;
        double d2 = ((entityplayer->posY + (double)entityplayer->getEyeHeight()) - posY) / d;
        double d3 = (entityplayer->posZ - posZ) / d;
        double d4 = std::sqrt(d1 * d1 + d2 * d2 + d3 * d3);
        double d5 = 1.0 - d4;
        if (d5 > 0.0)
        {
            d5 *= d5;
            motionX += (d1 / d4) * d5 * 0.10000000000000001;
            motionY += (d2 / d4) * d5 * 0.10000000000000001;
            motionZ += (d3 / d4) * d5 * 0.10000000000000001;
        }
    }
    moveEntity(motionX, motionY, motionZ);
    float f = 0.98f;
    if (onGround)
    {
        f = 0.5880001f;
        int i = worldObj->getBlockId(RevisionEngine::util::MathHelper::floor_double(posX), RevisionEngine::util::MathHelper::floor_double(boundingBox->minY) - 1, RevisionEngine::util::MathHelper::floor_double(posZ));
        if (i > 0)
        {
            f = Block::blocksList[i]->slipperiness * 0.98f;
        }
    }
    motionX *= f;
    motionY *= 0.98000001907348633;
    motionZ *= f;
    if (onGround)
    {
        motionY *= -0.89999997615814209;
    }
    xpColor++;
    xpOrbAge++;
    if (xpOrbAge >= 6000)
    {
        setEntityDead();
    }
}

bool EntityXPOrb::handleWaterMovement()
{
    return worldObj->handleMaterialAcceleration(boundingBox, Material::water, this);
}

void EntityXPOrb::dealFireDamage(int i)
{
    attackEntityFrom(DamageSource::inFire, i);
}

bool EntityXPOrb::attackEntityFrom(DamageSource* damagesource, int i)
{
    (void)damagesource;
    setBeenAttacked();
    xpOrbHealth -= i;
    if (xpOrbHealth <= 0)
    {
        setEntityDead();
    }
    return false;
}

void EntityXPOrb::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setShort("Health", static_cast<std::int16_t>(static_cast<std::int8_t>(xpOrbHealth)));
    nbttagcompound->setShort("Age", static_cast<std::int16_t>(xpOrbAge));
    nbttagcompound->setShort("Value", static_cast<std::int16_t>(xpValue));
}

void EntityXPOrb::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    xpOrbHealth = nbttagcompound->getShort("Health") & 0xff;
    xpOrbAge = nbttagcompound->getShort("Age");
    xpValue = nbttagcompound->getShort("Value");
}

void EntityXPOrb::onCollideWithPlayer(EntityPlayer* entityplayer)
{
    if (BetaContent::isBetaWorld(worldObj) || PocketContent::isPocketWorld(worldObj) || worldObj->multiplayerWorld)
    {
        return;
    }
    if (unusedPickupCooldown == 0 && entityplayer->xpCooldown == 0)
    {
        entityplayer->xpCooldown = 2;
        worldObj->playSoundAtEntity(this, "random.orb", 0.1f, 0.5f * ((rand->nextFloat() - rand->nextFloat()) * 0.7f + 1.8f));
        entityplayer->onItemPickup(this, 1);
        entityplayer->increaseXP(xpValue);
        setEntityDead();
    }
}

int EntityXPOrb::getXpValue() const
{
    return xpValue;
}

int EntityXPOrb::getTextureByXP() const
{
    if (xpValue >= 2477)
    {
        return 10;
    }
    if (xpValue >= 1237)
    {
        return 9;
    }
    if (xpValue >= 617)
    {
        return 8;
    }
    if (xpValue >= 307)
    {
        return 7;
    }
    if (xpValue >= 149)
    {
        return 6;
    }
    if (xpValue >= 73)
    {
        return 5;
    }
    if (xpValue >= 37)
    {
        return 4;
    }
    if (xpValue >= 17)
    {
        return 3;
    }
    if (xpValue >= 7)
    {
        return 2;
    }
    return xpValue < 3 ? 0 : 1;
}

int EntityXPOrb::getXPSplit(int i)
{
    if (i >= 2477)
    {
        return 2477;
    }
    if (i >= 1237)
    {
        return 1237;
    }
    if (i >= 617)
    {
        return 617;
    }
    if (i >= 307)
    {
        return 307;
    }
    if (i >= 149)
    {
        return 149;
    }
    if (i >= 73)
    {
        return 73;
    }
    if (i >= 37)
    {
        return 37;
    }
    if (i >= 17)
    {
        return 17;
    }
    if (i >= 7)
    {
        return 7;
    }
    return i < 3 ? 1 : 3;
}

} // namespace RevisionEngine