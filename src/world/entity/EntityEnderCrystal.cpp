#include "world/entity/EntityEnderCrystal.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/entity/DamageSource.h"
#include "world/entity/monster/EntityDragon.h"
#include "world/entity/DataWatcher.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

EntityEnderCrystal::EntityEnderCrystal(World* world) : Entity(world), field_41032_a(0), field_41031_b(5)
{
    entityInit();
    preventEntitySpawning = true;
    setSize(2.0f, 2.0f);
    yOffset = height / 2.0f;
    field_41031_b = 5;
    field_41032_a = rand->nextInt(0x186a0);
}

EntityEnderCrystal::EntityEnderCrystal(World* world, double d, double d1, double d2) : EntityEnderCrystal(world)
{
    setPosition(d, d1, d2);
}

const std::string EntityEnderCrystal::getEntityString()
{
    return "EnderCrystal";
}

bool EntityEnderCrystal::canTriggerWalking()
{
    return false;
}

void EntityEnderCrystal::entityInit()
{
    dataWatcher->addObject(8, static_cast<std::int32_t>(field_41031_b));
}

void EntityEnderCrystal::onUpdate()
{
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    field_41032_a++;
    dataWatcher->updateObject(8, static_cast<std::int32_t>(field_41031_b));
    int i = RevisionEngine::util::MathHelper::floor_double(posX);
    int j = RevisionEngine::util::MathHelper::floor_double(posY);
    int k = RevisionEngine::util::MathHelper::floor_double(posZ);
    if (worldObj->getBlockId(i, j, k) != Block::fire->blockID)
    {
        worldObj->setBlockWithNotify(i, j, k, Block::fire->blockID);
    }
}

void EntityEnderCrystal::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    (void)nbttagcompound;
}

void EntityEnderCrystal::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    (void)nbttagcompound;
}

float EntityEnderCrystal::getShadowSize()
{
    return 0.0f;
}

bool EntityEnderCrystal::canBeCollidedWith()
{
    return true;
}

bool EntityEnderCrystal::attackEntityFrom(DamageSource* damagesource, int i)
{
    (void)i;
    if (damagesource != nullptr && dynamic_cast<EntityDragon*>(damagesource->getEntity()) != nullptr)
    {
        return false;
    }
    if (!isDead && !worldObj->multiplayerWorld)
    {
        field_41031_b = 0;
        if (field_41031_b <= 0)
        {
            if (!worldObj->multiplayerWorld)
            {
                setEntityDead();
                worldObj->createExplosion(nullptr, posX, posY, posZ, 6.0f);
                std::vector<Entity*>& entities = worldObj->getLoadedEntityList();
                for (Entity* e : entities)
                {
                    EntityDragon* dragon = dynamic_cast<EntityDragon*>(e);
                    if (dragon != nullptr)
                    {
                        dragon->handleCrystalDestroyed(damagesource);
                        break;
                    }
                }
            }
            else
            {
                setEntityDead();
            }
        }
    }
    return true;
}

std::string EntityEnderCrystal::getEntityTexture()
{
    return "";
}

} // namespace RevisionEngine

