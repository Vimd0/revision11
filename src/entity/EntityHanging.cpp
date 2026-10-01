#include "entity/EntityHanging.h"

#include "entity/DamageSource.h"
#include "entity/EntityItem.h"
#include "entity/EntityPlayer.h"
#include "entity/PlayerCapabilities.h"
#include "block/Material.h"
#include "item/ItemStack.h"
#include "nbt/NBTTagCompound.h"
#include "util/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "world/World.h"

#include <algorithm>

namespace RevisionEngine
{

EntityHanging::EntityHanging(World* world) : Entity(world), xPosition(0), yPosition(0), zPosition(0), tickCounter1(0), direction(0)
{
    yOffset = 0.0f;
    setSize(0.5f, 0.5f);
}

EntityHanging::EntityHanging(World* world, int x, int y, int z, int dir) : Entity(world), xPosition(x), yPosition(y), zPosition(z), tickCounter1(0), direction(0)
{
    (void)dir;
    yOffset = 0.0f;
    setSize(0.5f, 0.5f);
}

float EntityHanging::offsetForPixelSize(int i)
{
    if (i == 32)
    {
        return 0.5f;
    }
    return i != 64 ? 0.0f : 0.5f;
}

void EntityHanging::setDirection(int i)
{
    direction = i;
    // Java 1.5.2: paintings placed on the -Z or +Z wall read their yaw from
    // the opposite direction table; wall-mounted faces keep i * 90.
    if (i == 0 || i == 2)
    {
        int opposite = i == 0 ? 2 : 0;
        prevRotationYaw = rotationYaw = static_cast<float>(opposite * 90);
    }
    else
    {
        prevRotationYaw = rotationYaw = static_cast<float>(i * 90);
    }
    float fWidth = static_cast<float>(getWidthPixels());
    float fHeight = static_cast<float>(getHeightPixels());
    float fDepth = static_cast<float>(getWidthPixels());
    if (i != 2 && i != 0)
    {
        fWidth = 0.5f;
    }
    else
    {
        fDepth = 0.5f;
    }
    fWidth /= 32.0f;
    fHeight /= 32.0f;
    fDepth /= 32.0f;
    float x = static_cast<float>(xPosition) + 0.5f;
    float y = static_cast<float>(yPosition) + 0.5f;
    float z = static_cast<float>(zPosition) + 0.5f;
    float offset = 0.5625f;
    if (i == 2)
    {
        z -= offset;
    }
    if (i == 1)
    {
        x -= offset;
    }
    if (i == 0)
    {
        z += offset;
    }
    if (i == 3)
    {
        x += offset;
    }
    if (i == 2)
    {
        x -= offsetForPixelSize(getWidthPixels());
    }
    if (i == 1)
    {
        z += offsetForPixelSize(getWidthPixels());
    }
    if (i == 0)
    {
        x += offsetForPixelSize(getWidthPixels());
    }
    if (i == 3)
    {
        z -= offsetForPixelSize(getWidthPixels());
    }
    y += offsetForPixelSize(getHeightPixels());
    setPosition(x, y, z);
    float inset = -0.03125f;
    boundingBox->setBounds(x - fWidth - inset, y - fHeight - inset, z - fDepth - inset, x + fWidth + inset, y + fHeight + inset, z + fDepth + inset);
}

int EntityHanging::getDirection() const
{
    return direction;
}

void EntityHanging::onUpdate()
{
    if (tickCounter1++ == 100 && !worldObj->multiplayerWorld)
    {
        tickCounter1 = 0;
        if (!isDead && !onValidSurface())
        {
            setEntityDead();
            dropItemStack();
        }
    }
}

bool EntityHanging::onValidSurface()
{
    if (worldObj->getCollidingBoundingBoxes(this, boundingBox).size() > 0)
    {
        return false;
    }
    int i = std::max(1, getWidthPixels() / 16);
    int j = std::max(1, getHeightPixels() / 16);
    int k = xPosition;
    int l = yPosition;
    int i1 = zPosition;
    if (direction == 0)
    {
        k = RevisionEngine::util::MathHelper::floor_double(posX - static_cast<double>(static_cast<float>(getWidthPixels()) / 32.0f));
    }
    if (direction == 1)
    {
        i1 = RevisionEngine::util::MathHelper::floor_double(posZ - static_cast<double>(static_cast<float>(getWidthPixels()) / 32.0f));
    }
    if (direction == 2)
    {
        k = RevisionEngine::util::MathHelper::floor_double(posX - static_cast<double>(static_cast<float>(getWidthPixels()) / 32.0f));
    }
    if (direction == 3)
    {
        i1 = RevisionEngine::util::MathHelper::floor_double(posZ - static_cast<double>(static_cast<float>(getWidthPixels()) / 32.0f));
    }
    l = RevisionEngine::util::MathHelper::floor_double(posY - static_cast<double>(static_cast<float>(getHeightPixels()) / 32.0f));
    for (int j1 = 0; j1 < i; j1++)
    {
        for (int k1 = 0; k1 < j; k1++)
        {
            Material* material;
            if (direction != 2 && direction != 0)
            {
                material = worldObj->getBlockMaterial(xPosition, l + k1, i1 + j1);
            }
            else
            {
                material = worldObj->getBlockMaterial(k + j1, l + k1, zPosition);
            }
            if (!material->isSolid())
            {
                return false;
            }
        }
    }
    std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(this, boundingBox);
    for (std::size_t l1 = 0; l1 < list.size(); l1++)
    {
        if (dynamic_cast<EntityHanging*>(list[l1]) != nullptr)
        {
            return false;
        }
    }
    return true;
}

bool EntityHanging::canBeCollidedWith()
{
    return true;
}

// Java 1.5.2 EntityHanging.java:215. A player attack destroys the hanging
// outright, so EntityPlayer skips the whole damage/tool-durability block.
bool EntityHanging::func_85031_j(Entity* entity)
{
    EntityPlayer* entityplayer = dynamic_cast<EntityPlayer*>(entity);
    if (entityplayer != nullptr)
    {
        return attackEntityFrom(DamageSource::causePlayerDamage(entityplayer), 0);
    }
    return false;
}

bool EntityHanging::attackEntityFrom(DamageSource* damagesource, int)
{
    if (isEntityInvulnerable())
    {
        return false;
    }
    if (isDead || worldObj->multiplayerWorld)
    {
        return true;
    }
    setEntityDead();
    setBeenAttacked();
    EntityPlayer* entityplayer = nullptr;
    if (damagesource != nullptr && damagesource->getEntity() != nullptr)
    {
        entityplayer = dynamic_cast<EntityPlayer*>(damagesource->getEntity());
    }
    if (entityplayer != nullptr && entityplayer->capabilities->depleteBuckets)
    {
        return true;
    }
    dropItemStack();
    return true;
}

void EntityHanging::moveEntity(double d, double d1, double d2)
{
    if (!worldObj->multiplayerWorld && !isDead && d * d + d1 * d1 + d2 * d2 > 0.0)
    {
        setEntityDead();
        dropItemStack();
    }
}

void EntityHanging::addVelocity(double d, double d1, double d2)
{
    if (!worldObj->multiplayerWorld && !isDead && d * d + d1 * d1 + d2 * d2 > 0.0)
    {
        setEntityDead();
        dropItemStack();
    }
}

void EntityHanging::entityInit()
{
}

void EntityHanging::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setByte("Direction", static_cast<std::int8_t>(direction));
    nbttagcompound->setInteger("TileX", xPosition);
    nbttagcompound->setInteger("TileY", yPosition);
    nbttagcompound->setInteger("TileZ", zPosition);
    switch (direction)
    {
        case 0:
            nbttagcompound->setByte("Dir", 2);
            break;
        case 1:
            nbttagcompound->setByte("Dir", 1);
            break;
        case 2:
            nbttagcompound->setByte("Dir", 0);
            break;
        case 3:
            nbttagcompound->setByte("Dir", 3);
            break;
    }
}

void EntityHanging::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    if (nbttagcompound->hasKey("Direction"))
    {
        direction = nbttagcompound->getByte("Direction");
    }
    else
    {
        switch (nbttagcompound->getByte("Dir"))
        {
            case 0:
                direction = 2;
                break;
            case 1:
                direction = 1;
                break;
            case 2:
                direction = 0;
                break;
            case 3:
                direction = 3;
                break;
        }
    }
    xPosition = nbttagcompound->getInteger("TileX");
    yPosition = nbttagcompound->getInteger("TileY");
    zPosition = nbttagcompound->getInteger("TileZ");
    setDirection(direction);
}

} // namespace RevisionEngine
