#include "world/entity/monster/EntityMagmaCube.h"

#include "world/entity/DamageSource.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"

namespace RevisionEngine
{

EntityMagmaCube::EntityMagmaCube(World* world) : EntitySlime(world)
{
    texture = "/mob/lava.png";
    immuneToFire = true;
    landMovementFactor = 0.2f;
}

const std::string EntityMagmaCube::getEntityString()
{
    return "MagmaCube";
}

bool EntityMagmaCube::getCanSpawnHere()
{
    return worldObj->difficultySetting > 0 && worldObj->checkIfAABBIsClear(boundingBox) && worldObj->getCollidingBoundingBoxes(this, boundingBox).size() == 0 && !worldObj->getIsAnyLiquid(boundingBox);
}

int EntityMagmaCube::getTotalArmorValue()
{
    return getSlimeSize() * 3;
}

int EntityMagmaCube::getEntityBrightnessForRender(float f)
{
    (void)f;
    return 0xf000f0;
}

float EntityMagmaCube::getEntityBrightness(float f)
{
    (void)f;
    return 1.0f;
}

std::string EntityMagmaCube::func_40135_ac()
{
    return "flame";
}

EntitySlime* EntityMagmaCube::func_40132_ae()
{
    return new EntityMagmaCube(worldObj);
}

int EntityMagmaCube::getDropItemId()
{
    return Item::magmaCream->shiftedIndex;
}

void EntityMagmaCube::dropFewItems(bool flag, int i)
{
    (void)flag;
    int j = getDropItemId();
    if (j > 0 && getSlimeSize() > 1)
    {
        int k = rand->nextInt(4) - 2;
        if (i > 0)
        {
            k += rand->nextInt(i + 1);
        }
        for (int l = 0; l < k; l++)
        {
            dropItem(j, 1);
        }
    }
}

bool EntityMagmaCube::isBurning()
{
    return false;
}

int EntityMagmaCube::getJumpDelay()
{
    return EntitySlime::getJumpDelay() * 4;
}

void EntityMagmaCube::func_40136_ag()
{
    squishFactor *= 0.9f;
}

void EntityMagmaCube::jump()
{
    motionY = 0.42f + (float)getSlimeSize() * 0.1f;
    isAirBorne = true;
}

void EntityMagmaCube::fall(float f)
{
    (void)f;
}

bool EntityMagmaCube::func_40137_ah()
{
    return true;
}

int EntityMagmaCube::func_40130_ai()
{
    return EntitySlime::func_40130_ai() + 2;
}

std::string EntityMagmaCube::getHurtSound()
{
    return "mob.magmacube.jump";
}

std::string EntityMagmaCube::getDeathSound()
{
    return "mob.magmacube.jump";
}

std::string EntityMagmaCube::func_40138_aj()
{
    if (getSlimeSize() > 1)
    {
        return "mob.magmacube.jump";
    }
    else
    {
        return "mob.magmacube.jump";
    }
}

bool EntityMagmaCube::handleLavaMovement()
{
    return false;
}

bool EntityMagmaCube::func_40134_ak()
{
    return true;
}

} // namespace RevisionEngine

