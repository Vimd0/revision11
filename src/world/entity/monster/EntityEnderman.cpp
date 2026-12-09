#include "world/entity/monster/EntityEnderman.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockGrass.h"
#include "world/level/block/BlockFlower.h"
#include "world/level/block/BlockMycelium.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/DamageSource.h"
#include "world/entity/EntityDamageSourceIndirect.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/level/material/Material.h"
#include "world/level/World.h"
#include "nbt/NBTTagCompound.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/EnvironmentMode.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

#include <cstring>

namespace RevisionEngine
{

using RevisionEngine::util::MathHelper;

namespace
{
    bool canCarryBlockId(int id)
    {
        static bool table[256] = {};
        static bool inited = false;
        if (!inited)
        {
            table[Block::grass->blockID] = true;
            table[Block::dirt->blockID] = true;
            table[Block::sand->blockID] = true;
            table[Block::gravel->blockID] = true;
            table[Block::plantYellow->blockID] = true;
            table[Block::plantRed->blockID] = true;
            table[Block::mushroomBrown->blockID] = true;
            table[Block::mushroomRed->blockID] = true;
            table[Block::tnt->blockID] = true;
            table[Block::cactus->blockID] = true;
            table[Block::blockClay->blockID] = true;
            table[Block::pumpkin->blockID] = true;
            table[Block::melon->blockID] = true;
            table[Block::mycelium->blockID] = true;
            inited = true;
        }
        if (id < 0 || id >= 256) return false;
        return table[id];
    }
}

EntityEnderman::EntityEnderman(World* world) : EntityMob(world), isAttacking(false), teleportDelay(0), field_35185_e(0), wasAngry(false)
{
    entityInit();
    texture = "/mob/enderman.png";
    moveSpeed = 0.2f;
    attackStrength = 7;
    setSize(0.6f, 2.9f);
    stepHeight = 1.0f;
    setEntityHealth(getMaxHealth());
}

const std::string EntityEnderman::getEntityString()
{
    return "Enderman";
}

void EntityEnderman::entityInit()
{
    EntityLiving::entityInit();
    dataWatcher->addObject(16, static_cast<std::int8_t>(0));
    dataWatcher->addObject(17, static_cast<std::int8_t>(0));
}

int EntityEnderman::getMaxHealth()
{
    return 40;
}

void EntityEnderman::onLivingUpdate()
{
    if (isWet())
    {
        attackEntityFrom(DamageSource::drown, 1);
    }
    moveSpeed = entityToAttack == nullptr ? 0.3f : 6.5f;
    if (!worldObj->multiplayerWorld)
    {
        if (getCarried() == 0)
        {
            if (rand->nextInt(20) == 0)
            {
                int i = MathHelper::floor_double((posX - 2.0) + rand->nextDouble() * 4.0);
                int j = MathHelper::floor_double(posY + rand->nextDouble() * 3.0);
                int k = MathHelper::floor_double((posZ - 2.0) + rand->nextDouble() * 4.0);
                int l = worldObj->getBlockId(i, j, k);
                if (canCarryBlockId(l))
                {
                    setCarried(worldObj->getBlockId(i, j, k));
                    setCarryingData(worldObj->getBlockMetadata(i, j, k));
                    worldObj->setBlockWithNotify(i, j, k, 0);
                }
            }
        }
        else if (rand->nextInt(2000) == 0)
        {
            int i = MathHelper::floor_double((posX - 1.0) + rand->nextDouble() * 2.0);
            int j = MathHelper::floor_double(posY + rand->nextDouble() * 2.0);
            int k = MathHelper::floor_double((posZ - 1.0) + rand->nextDouble() * 2.0);
            int l = worldObj->getBlockId(i, j, k);
            int i1 = worldObj->getBlockId(i, j - 1, k);
            if (l == 0 && i1 > 0 && Block::blocksList[i1]->renderAsNormalBlock())
            {
                worldObj->setBlockAndMetadataWithNotify(i, j, k, getCarried(), getCarryingData());
                setCarried(0);
            }
        }
    }
    if (isBetaStyle())
    {
        // b1.8 EntityEnderman.onLivingUpdate spawns one motionless
        // "largesmoke" mote per tick, positioned anywhere inside the body box
        // and with no initial velocity. The drifting two-particle portal aura
        // belongs to the later Java Enderman.
        worldObj->spawnParticle("largesmoke", posX + (rand->nextDouble() - 0.5) * (double)width, posY + rand->nextDouble() * (double)height, posZ + (rand->nextDouble() - 0.5) * (double)width, 0.0, 0.0, 0.0);
    }
    else
    {
        for (int k = 0; k < 2; k++)
        {
            worldObj->spawnParticle("portal", posX + (rand->nextDouble() - 0.5) * (double)width, (posY + rand->nextDouble() * (double)height) - 0.25, posZ + (rand->nextDouble() - 0.5) * (double)width, (rand->nextDouble() - 0.5) * 2.0, -rand->nextDouble(), (rand->nextDouble() - 0.5) * 2.0);
        }
    }
    if (worldObj->isDaytime() && !worldObj->multiplayerWorld)
    {
        float f = getEntityBrightness(1.0f);
        if (f > 0.5f && worldObj->canBlockSeeTheSky(MathHelper::floor_double(posX), MathHelper::floor_double(posY), MathHelper::floor_double(posZ)) &&
            rand->nextFloat() * 30.0f < (f - 0.4f) * 2.0f)
        {
            entityToAttack = nullptr;
            teleportRandomly();
        }
    }
    if (isWet())
    {
        entityToAttack = nullptr;
        teleportRandomly();
    }
    isJumping = false;
    if (entityToAttack != nullptr)
    {
        faceEntity(entityToAttack, 100.0f, 100.0f);
    }
    if (!worldObj->multiplayerWorld && isEntityAlive())
    {
        if (entityToAttack != nullptr)
        {
            EntityPlayer* player = dynamic_cast<EntityPlayer*>(entityToAttack);
            if (player != nullptr && shouldAttackPlayer(player))
            {
                moveStrafing = moveForward = 0.0f;
                moveSpeed = 0.0f;
                if (entityToAttack->getDistanceSqToEntity(this) < 16.0)
                {
                    teleportRandomly();
                }
                teleportDelay = 0;
            }
            else if (entityToAttack->getDistanceSqToEntity(this) > 256.0 && teleportDelay++ >= 30 && teleportToEntity(entityToAttack))
            {
                teleportDelay = 0;
            }
        }
        else
        {
            teleportDelay = 0;
        }
    }
    EntityMob::onLivingUpdate();

    // The stare cue follows the neutral-to-angry transition, not the player's gaze.
    // A neutral Enderman re-arms it for the next time it becomes angry.
    const bool angry = entityToAttack != nullptr;
    if (angry && !wasAngry && !isBetaStyle())
    {
        worldObj->playSoundAtEntity(this, "mob.endermen.stare", 1.0f, (rand->nextFloat() - rand->nextFloat()) * 0.2f + 1.0f);
    }
    wasAngry = angry;
    isAttacking = angry;
}

bool EntityEnderman::shouldAttackPlayer(EntityPlayer* entityplayer)
{
    ItemStack* itemstack = entityplayer->inventory->armorInventory[3];
    if (itemstack != nullptr && itemstack->itemID == Block::pumpkin->blockID)
    {
        return false;
    }
    RevisionEngine::util::Vec3D* vec3d = entityplayer->getLook(1.0f)->normalize();
    RevisionEngine::util::Vec3D* vec3d1 = RevisionEngine::util::Vec3D::createVector(posX - entityplayer->posX, (boundingBox->minY + (double)(height / 2.0f)) - (entityplayer->posY + (double)entityplayer->getEyeHeight()), posZ - entityplayer->posZ);
    double d = vec3d1->lengthVector();
    vec3d1 = vec3d1->normalize();
    double d1 = vec3d->dotProduct(*vec3d1);
    if (d1 > 1.0 - 0.025 / d)
    {
        return canEntityBeSeen(entityplayer);
    }
    else
    {
        return false;
    }
}

bool EntityEnderman::attackEntityFrom(DamageSource* damagesource, int i)
{
    if (dynamic_cast<EntityDamageSourceIndirect*>(damagesource) != nullptr)
    {
        for (int j = 0; j < 64; j++)
        {
            if (teleportRandomly())
            {
                return true;
            }
        }
        return false;
    }
    else
    {
        return EntityMob::attackEntityFrom(damagesource, i);
    }
}

Entity* EntityEnderman::findPlayerToAttack()
{
    EntityPlayer* entityplayer = worldObj->getClosestVulnerablePlayerToEntity(this, 64.0);
    if (entityplayer != nullptr)
    {
        if (shouldAttackPlayer(entityplayer))
        {
            if (field_35185_e++ == 5)
            {
                field_35185_e = 0;
                return entityplayer;
            }
        }
        else
        {
            field_35185_e = 0;
        }
    }
    return nullptr;
}

bool EntityEnderman::teleportRandomly()
{
    double d = posX + (rand->nextDouble() - 0.5) * 64.0;
    double d1 = posY + (double)(rand->nextInt(64) - 32);
    double d2 = posZ + (rand->nextDouble() - 0.5) * 64.0;
    return teleportTo(d, d1, d2);
}

bool EntityEnderman::teleportToEntity(Entity* entity)
{
    RevisionEngine::util::Vec3D* vec3d = RevisionEngine::util::Vec3D::createVector(posX - entity->posX, ((boundingBox->minY + (double)(height / 2.0f)) - entity->posY) + (double)entity->getEyeHeight(), posZ - entity->posZ);
    vec3d = vec3d->normalize();
    double d = 16.0;
    double d1 = (posX + (rand->nextDouble() - 0.5) * 8.0) - vec3d->xCoord * d;
    double d2 = (posY + (double)(rand->nextInt(16) - 8)) - vec3d->yCoord * d;
    double d3 = (posZ + (rand->nextDouble() - 0.5) * 8.0) - vec3d->zCoord * d;
    return teleportTo(d1, d2, d3);
}

bool EntityEnderman::teleportTo(double d, double d1, double d2)
{
    double d3 = posX;
    double d4 = posY;
    double d5 = posZ;
    posX = d;
    posY = d1;
    posZ = d2;
    bool flag = false;
    int i = MathHelper::floor_double(posX);
    int j = MathHelper::floor_double(posY);
    int k = MathHelper::floor_double(posZ);
    if (worldObj->blockExists(i, j, k))
    {
        bool flag1;
        for (flag1 = false; !flag1 && j > 0; )
        {
            int i1 = worldObj->getBlockId(i, j - 1, k);
            if (i1 == 0 || !Block::blocksList[i1]->blockMaterial->getIsSolid())
            {
                posY--;
                j--;
            }
            else
            {
                flag1 = true;
            }
        }
        if (flag1)
        {
            setPosition(posX, posY, posZ);
            if (worldObj->getCollidingBoundingBoxes(this, boundingBox).size() == 0 && !worldObj->getIsAnyLiquid(boundingBox))
            {
                flag = true;
            }
        }
    }
    if (!flag)
    {
        setPosition(d3, d4, d5);
        return false;
    }
    // The beta teleport trail is a path of large smoke, not portal particles.
    const char* teleportParticle = isBetaStyle() ? "largesmoke" : "portal";
    int l = 128;
    for (int j1 = 0; j1 < l; j1++)
    {
        double d6 = (double)j1 / ((double)l - 1.0);
        float f = (rand->nextFloat() - 0.5f) * 0.2f;
        float f1 = (rand->nextFloat() - 0.5f) * 0.2f;
        float f2 = (rand->nextFloat() - 0.5f) * 0.2f;
        double d7 = d3 + (posX - d3) * d6 + (rand->nextDouble() - 0.5) * (double)width * 2.0;
        double d8 = d4 + (posY - d4) * d6 + rand->nextDouble() * (double)height;
        double d9 = d5 + (posZ - d5) * d6 + (rand->nextDouble() - 0.5) * (double)width * 2.0;
        worldObj->spawnParticle(teleportParticle, d7, d8, d9, f, f1, f2);
    }
    if (!isBetaStyle())
    {
        // Beta teleports silently.
        worldObj->playSoundEffect(d3, d4, d5, "mob.endermen.portal", 1.0f, 1.0f);
        worldObj->playSoundAtEntity(this, "mob.endermen.portal", 1.0f, 1.0f);
    }
    return true;
}

int EntityEnderman::getCarried()
{
    return dataWatcher->getWatchableObjectByte(16);
}

void EntityEnderman::setCarried(int i)
{
    dataWatcher->updateObject(16, static_cast<std::int8_t>(i & 0xff));
}

int EntityEnderman::getCarryingData()
{
    return dataWatcher->getWatchableObjectByte(17);
}

void EntityEnderman::setCarryingData(int i)
{
    dataWatcher->updateObject(17, static_cast<std::int8_t>(i & 0xff));
}

Block* EntityEnderman::getCarriedBlock()
{
    int i = getCarried();
    return i > 0 ? Block::blocksList[i] : nullptr;
}

double EntityEnderman::getMountedYOffset()
{
    return (double)height * 0.75 - 0.5;
}

std::string EntityEnderman::getLivingSound()
{
    if (isBetaStyle())
    {
        // b1.8's Enderman borrowed the zombie voice set.
        return "mob.zombie";
    }
    return entityToAttack != nullptr ? "mob.endermen.scream" : "mob.endermen.idle";
}

std::string EntityEnderman::getHurtSound()
{
    return isBetaStyle() ? "mob.zombiehurt" : "mob.endermen.hit";
}

std::string EntityEnderman::getDeathSound()
{
    return isBetaStyle() ? "mob.zombiedeath" : "mob.endermen.death";
}

bool EntityEnderman::isBetaStyle() const
{
    return util::EnvironmentMode::isBeta() || util::EnvironmentMode::isBetaTerrain();
}

int EntityEnderman::getDropItemId()
{
    return Item::enderPearl->shiftedIndex;
}

void EntityEnderman::dropFewItems(bool, int i)
{
    int j = getDropItemId();
    if (j > 0)
    {
        int k = rand->nextInt(2 + i);
        for (int l = 0; l < k; l++)
        {
            dropItem(j, 1);
        }
    }
}

void EntityEnderman::writeEntityToNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    EntityMob::writeEntityToNBT(nbttagcompound);
    nbttagcompound->setShort("carried", static_cast<short>(getCarried()));
    nbttagcompound->setShort("carriedData", static_cast<short>(getCarryingData()));
}

void EntityEnderman::readEntityFromNBT(RevisionEngine::nbt::NBTTagCompound* nbttagcompound)
{
    EntityMob::readEntityFromNBT(nbttagcompound);
    setCarried(nbttagcompound->getShort("carried"));
    setCarryingData(nbttagcompound->getShort("carriedData"));
}

} // namespace RevisionEngine
