#include "world/entity/animal/EntitySheep.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockTallGrass.h"
#include "world/entity/DamageSource.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemShears.h"
#include "world/item/ItemStack.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

const float EntitySheep::fleeceColorTable[16][3] = {
    {1.0f, 1.0f, 1.0f},
    {0.95f, 0.7f, 0.2f},
    {0.9f, 0.5f, 0.85f},
    {0.6f, 0.7f, 0.95f},
    {0.9f, 0.9f, 0.2f},
    {0.5f, 0.8f, 0.1f},
    {0.95f, 0.7f, 0.8f},
    {0.3f, 0.3f, 0.3f},
    {0.6f, 0.6f, 0.6f},
    {0.3f, 0.6f, 0.7f},
    {0.7f, 0.4f, 0.9f},
    {0.2f, 0.4f, 0.8f},
    {0.5f, 0.4f, 0.3f},
    {0.4f, 0.5f, 0.2f},
    {0.8f, 0.3f, 0.3f},
    {0.1f, 0.1f, 0.1f}
};

EntitySheep::EntitySheep(World* world) : EntityAnimal(world), field_44004_b(0)
{
    entityInit();
    texture = "/mob/sheep.png";
    setSize(0.9f, 1.3f);
    experienceValue = 3;
    setEntityHealth(getMaxHealth());
}

const std::string EntitySheep::getEntityString()
{
    return "Sheep";
}

void EntitySheep::entityInit()
{
    EntityAnimal::entityInit();
    dataWatcher->addObject(fleeceColorDataID, static_cast<std::int8_t>(0));
}

int EntitySheep::getMaxHealth()
{
    return 8;
}

bool EntitySheep::interact(EntityPlayer* entityplayer)
{
    ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
    if (itemstack != nullptr && itemstack->itemID == Item::shears->shiftedIndex && !getSheared() && !isChild())
    {
        if (!worldObj->multiplayerWorld)
        {
            setSheared(true);
            int i = 1 + rand->nextInt(3);
            for (int j = 0; j < i; j++)
            {
                EntityItem* entityitem = entityDropItem(new ItemStack(Block::cloth->blockID, 1, getFleeceColor()), 1.0f);
                entityitem->motionY += rand->nextFloat() * 0.05f;
                entityitem->motionX += (rand->nextFloat() - rand->nextFloat()) * 0.1f;
                entityitem->motionZ += (rand->nextFloat() - rand->nextFloat()) * 0.1f;
            }
        }
        itemstack->damageItem(1, entityplayer);
    }
    return EntityAnimal::interact(entityplayer);
}

void EntitySheep::onLivingUpdate()
{
    EntityAnimal::onLivingUpdate();
    if (field_44004_b > 0)
    {
        field_44004_b--;
    }
}

void EntitySheep::finalizeMobSpawn()
{
    setFleeceColor(getRandomFleeceColor(rand));
}

void EntitySheep::handleHealthUpdate(std::int8_t byte0)
{
    if (byte0 == 10)
    {
        field_44004_b = 40;
    }
    else
    {
        EntityAnimal::handleHealthUpdate(byte0);
    }
}

void EntitySheep::updateEntityActionState()
{
    EntityAnimal::updateEntityActionState();
    // Beta sheep do not eat grass.
    if (worldObj->isBetaWorldFeature())
    {
        return;
    }
    if (!hasPath() && field_44004_b <= 0 && (isChild() && rand->nextInt(50) == 0 || rand->nextInt(1000) == 0))
    {
        int i = MathHelper::floor_double(posX);
        int k = MathHelper::floor_double(posY);
        int i1 = MathHelper::floor_double(posZ);
        if (worldObj->getBlockId(i, k, i1) == Block::tallGrass->blockID && worldObj->getBlockMetadata(i, k, i1) == 1 || worldObj->getBlockId(i, k - 1, i1) == ((Block*)Block::grass)->blockID)
        {
            field_44004_b = 40;
            worldObj->setEntityState(this, static_cast<std::int8_t>(10));
        }
    }
    else if (field_44004_b == 4)
    {
        int j = MathHelper::floor_double(posX);
        int l = MathHelper::floor_double(posY);
        int j1 = MathHelper::floor_double(posZ);
        bool flag = false;
        if (worldObj->getBlockId(j, l, j1) == Block::tallGrass->blockID)
        {
            worldObj->playAuxSFX(2001, j, l, j1, Block::tallGrass->blockID + 256);
            worldObj->setBlockWithNotify(j, l, j1, 0);
            flag = true;
        }
        else if (worldObj->getBlockId(j, l - 1, j1) == ((Block*)Block::grass)->blockID)
        {
            worldObj->playAuxSFX(2001, j, l - 1, j1, ((Block*)Block::grass)->blockID);
            worldObj->setBlockWithNotify(j, l - 1, j1, Block::dirt->blockID);
            flag = true;
        }
        if (flag)
        {
            setSheared(false);
            if (isChild())
            {
                int k1 = getDelay() + 1200;
                if (k1 > 0)
                {
                    k1 = 0;
                }
                setDelay(k1);
            }
        }
    }
}

std::string EntitySheep::getLivingSound()
{
    return "mob.sheep";
}

std::string EntitySheep::getHurtSound()
{
    return "mob.sheep";
}

std::string EntitySheep::getDeathSound()
{
    return "mob.sheep";
}

int EntitySheep::getFleeceColor()
{
    return dataWatcher->getWatchableObjectByte(fleeceColorDataID) & 0xf;
}

void EntitySheep::setFleeceColor(int i)
{
    std::int8_t byte0 = dataWatcher->getWatchableObjectByte(fleeceColorDataID);
    dataWatcher->updateObject(fleeceColorDataID, static_cast<std::int8_t>(byte0 & 0xf0 | i & 0xf));
}

bool EntitySheep::getSheared()
{
    return (dataWatcher->getWatchableObjectByte(fleeceColorDataID) & 0x10) != 0;
}

void EntitySheep::setSheared(bool flag)
{
    std::int8_t byte0 = dataWatcher->getWatchableObjectByte(fleeceColorDataID);
    if (flag)
    {
        dataWatcher->updateObject(fleeceColorDataID, static_cast<std::int8_t>(byte0 | 0x10));
    }
    else
    {
        dataWatcher->updateObject(fleeceColorDataID, static_cast<std::int8_t>(byte0 & 0xffffffef));
    }
}

float EntitySheep::func_44003_c(float f)
{
    if (field_44004_b <= 0)
    {
        return 0.0f;
    }
    if (field_44004_b >= 4 && field_44004_b <= 36)
    {
        return 1.0f;
    }
    if (field_44004_b < 4)
    {
        return (static_cast<float>(field_44004_b) - f) / 4.0f;
    }
    return -(static_cast<float>(field_44004_b - 40) - f) / 4.0f;
}

float EntitySheep::func_44002_d(float f)
{
    if (field_44004_b > 4 && field_44004_b <= 36)
    {
        float f1 = (static_cast<float>(field_44004_b - 4) - f) / 32.0f;
        return 0.6283185f + 0.2199115f * MathHelper::sin(f1 * 28.7f);
    }
    if (field_44004_b > 0)
    {
        return 0.6283185f;
    }
    return rotationPitch / 57.29578f;
}

int EntitySheep::getRandomFleeceColor(RevisionEngine::util::Random* random)
{
    int i = random->nextInt(100);
    if (i < 5)
    {
        return 15;
    }
    if (i < 10)
    {
        return 7;
    }
    if (i < 15)
    {
        return 8;
    }
    if (i < 18)
    {
        return 12;
    }
    return random->nextInt(500) != 0 ? 0 : 6;
}

void EntitySheep::dropFewItems(bool, int)
{
    if (!getSheared())
    {
        entityDropItem(new ItemStack(Block::cloth->blockID, 1, getFleeceColor()), 0.0f);
    }
}

int EntitySheep::getExperiencePoints(EntityPlayer*)
{
    return 3;
}

void EntitySheep::jump()
{
    if (field_44004_b <= 0)
    {
        EntityAnimal::jump();
    }
}

bool EntitySheep::isMovementCeased()
{
    return field_44004_b > 0;
}

EntityAnimal* EntitySheep::spawnBabyAnimal(EntityAnimal* mate)
{
    EntitySheep* entitysheep = static_cast<EntitySheep*>(mate);
    EntitySheep* entitysheep1 = new EntitySheep(worldObj);
    if (rand->nextBoolean())
    {
        entitysheep1->setFleeceColor(getFleeceColor());
    }
    else
    {
        entitysheep1->setFleeceColor(entitysheep->getFleeceColor());
    }
    return entitysheep1;
}

void EntitySheep::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityAnimal::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setBoolean("Sheared", getSheared());
    nbttagcompound->setByte("Color", static_cast<std::int8_t>(getFleeceColor()));
}

void EntitySheep::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    EntityAnimal::readEntityFromNBT(nbttagcompound);
    setSheared(nbttagcompound->getBoolean("Sheared"));
    setFleeceColor(nbttagcompound->getByte("Color"));
}

} // namespace RevisionEngine

