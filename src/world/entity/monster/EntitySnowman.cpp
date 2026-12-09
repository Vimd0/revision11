#include "world/entity/monster/EntitySnowman.h"

#include "nbt/NBTTagCompound.h"
#include "world/level/block/Block.h"
#include "world/entity/DamageSource.h"
#include "world/entity/Entity.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/EntityMob.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/projectile/EntitySnowball.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemShears.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "world/level/WorldChunkManager.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

EntitySnowman::EntitySnowman(World* world) : EntitySnowmanBase(world), sheared(false)
{
    entityInit();
    texture = "/mob/snowman.png";
    setSize(0.4f, 1.8f);
    setEntityHealth(getMaxHealth());
}

const std::string EntitySnowman::getEntityString()
{
    return "SnowMan";
}

void EntitySnowman::entityInit()
{
    EntityLiving::entityInit();
}

int EntitySnowman::getMaxHealth()
{
    return 4;
}

void EntitySnowman::onLivingUpdate()
{
    EntitySnowmanBase::onLivingUpdate();
    if (entityToAttack == nullptr && !hasPath() && worldObj->rand->nextInt(100) == 0)
    {
        RevisionEngine::util::AxisAlignedBB* axisalignedbb = RevisionEngine::util::AxisAlignedBB::getBoundingBoxFromPool(posX, posY, posZ, posX + 1.0, posY + 1.0, posZ + 1.0)->expand(16.0, 4.0, 16.0);
        std::vector<Entity*>& list = worldObj->getEntitiesWithinAABB<EntityMob>(axisalignedbb);
        if (!list.empty())
        {
            setEntityToAttack(list[worldObj->rand->nextInt(static_cast<int>(list.size()))]);
        }
    }
    int i = RevisionEngine::util::MathHelper::floor_double(posX);
    int k = RevisionEngine::util::MathHelper::floor_double(posY);
    int i1 = RevisionEngine::util::MathHelper::floor_double(posZ);
    if (worldObj->getWorldChunkManager()->getTemperature(i, k, i1) > 1.0f)
    {
        attackEntityFrom(DamageSource::onFire, 1);
    }
    for (int j = 0; j < 4; j++)
    {
        int l = RevisionEngine::util::MathHelper::floor_double(posX + (double)((float)((j % 2) * 2 - 1) * 0.25f));
        int j1 = RevisionEngine::util::MathHelper::floor_double(posY);
        int k1 = RevisionEngine::util::MathHelper::floor_double(posZ + (double)((float)(((j / 2) % 2) * 2 - 1) * 0.25f));
        if (worldObj->getBlockId(l, j1, k1) == 0 && worldObj->getWorldChunkManager()->getTemperature(l, j1, k1) < 0.8f && Block::snow->canPlaceBlockAt(worldObj, l, j1, k1))
        {
            worldObj->setBlockWithNotify(l, j1, k1, Block::snow->blockID);
        }
    }
}

void EntitySnowman::attackEntity(Entity* entity, float f)
{
    if (f < 10.0f)
    {
        double d = entity->posX - posX;
        double d1 = entity->posZ - posZ;
        if (attackTime == 0)
        {
            EntitySnowball* entitysnowball = new EntitySnowball(worldObj, this);
            double d2 = (entity->posY + (double)entity->getEyeHeight()) - 1.1000000238418579 - entitysnowball->posY;
            float f1 = RevisionEngine::util::MathHelper::sqrt_double(d * d + d1 * d1) * 0.2f;
            worldObj->playSoundAtEntity(this, "random.bow", 1.0f, 1.0f / (rand->nextFloat() * 0.4f + 0.8f));
            worldObj->spawnEntityInWorld(entitysnowball);
            entitysnowball->setThrowableHeading(d, d2 + (double)f1, d1, 1.6f, 12.0f);
            attackTime = 10;
        }
        rotationYaw = (float)((RevisionEngine::util::MathHelper::atan2(d1, d) * 180.0) / 3.1415927410125732) - 90.0f;
        hasAttacked = true;
    }
}

int EntitySnowman::getDropItemId()
{
    return Item::snowball->shiftedIndex;
}

void EntitySnowman::dropFewItems(bool flag, int i)
{
    (void)flag;
    (void)i;
    int j = rand->nextInt(16);
    for (int k = 0; k < j; k++)
    {
        dropItem(Item::snowball->shiftedIndex, 1);
    }
}

std::string EntitySnowman::getEntityTexture()
{
    return "/mob/snowman.png";
}

bool EntitySnowman::getSheared()
{
    return sheared;
}

void EntitySnowman::setSheared(bool flag)
{
    sheared = flag;
}

bool EntitySnowman::interact(EntityPlayer* entityplayer)
{
    // A harmless feature that was never included in our target versions.
    // Except for the fact that it drops a pumpkin, its shear behavior is identical to that of a mushroom.
    ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
    if (itemstack != nullptr && itemstack->itemID == Item::shears->shiftedIndex && !getSheared())
    {
        if (!worldObj->multiplayerWorld)
        {
            setSheared(true);
            worldObj->spawnParticle("largeexplode", posX, posY + static_cast<double>(height / 2.0f), posZ, 0.0, 0.0, 0.0);
            EntityItem* entityitem = entityDropItem(new ItemStack(Block::pumpkin, 1), 1.0f);
            entityitem->motionY += rand->nextFloat() * 0.05f;
            entityitem->motionX += (rand->nextFloat() - rand->nextFloat()) * 0.1f;
            entityitem->motionZ += (rand->nextFloat() - rand->nextFloat()) * 0.1f;
        }
        itemstack->damageItem(1, entityplayer);
        return true;
    }
    return EntitySnowmanBase::interact(entityplayer);
}

void EntitySnowman::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntitySnowmanBase::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setBoolean("Sheared", getSheared());
}

void EntitySnowman::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntitySnowmanBase::readEntityFromNBT(nbttagcompound);
    setSheared(nbttagcompound->getBoolean("Sheared"));
}

} // namespace RevisionEngine

