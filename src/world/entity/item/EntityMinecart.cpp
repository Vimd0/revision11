#include "world/entity/item/EntityMinecart.h"

#include <cmath>

#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagList.h"
#include "world/level/block/Block.h"
#include "world/level/block/BlockRail.h"
#include "world/entity/DamageSource.h"
#include "world/entity/DataWatcher.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/item/Item.h"
#include "world/item/ItemStack.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

namespace
{

const int field_855_j[10][2][3] = {
    {{0, 0, -1}, {0, 0, 1}},
    {{-1, 0, 0}, {1, 0, 0}},
    {{-1, -1, 0}, {1, 0, 0}},
    {{-1, 0, 0}, {1, -1, 0}},
    {{0, 0, -1}, {0, -1, 1}},
    {{0, -1, -1}, {0, 0, 1}},
    {{0, 0, 1}, {1, 0, 0}},
    {{0, 0, 1}, {-1, 0, 0}},
    {{0, 0, -1}, {-1, 0, 0}},
    {{0, 0, -1}, {1, 0, 0}}
};

} // namespace

namespace RevisionEngine
{

EntityMinecart::EntityMinecart(World* world)
    : Entity(world)
{
    for (int i = 0; i < 36; i++)
    {
        cargoItems[i] = nullptr;
    }
    fuel = 0;
    field_856_i = false;
    preventEntitySpawning = true;
    setSize(0.98f, 0.7f);
    yOffset = height / 2.0f;
    entityInit();
}

bool EntityMinecart::canTriggerWalking()
{
    return false;
}

void EntityMinecart::entityInit()
{
    dataWatcher->addObject(16, (std::int8_t)0);
    dataWatcher->addObject(17, (std::int32_t)0);
    dataWatcher->addObject(18, (std::int32_t)1);
    dataWatcher->addObject(19, (std::int32_t)0);
}

util::AxisAlignedBB* EntityMinecart::getCollisionBox(Entity* entity)
{
    return entity->boundingBox;
}

util::AxisAlignedBB* EntityMinecart::getBoundingBox()
{
    return nullptr;
}

bool EntityMinecart::canBePushed()
{
    return true;
}

EntityMinecart::EntityMinecart(World* world, double d, double d1, double d2, int i) : EntityMinecart(world)
{
    setPosition(d, d1 + (double)yOffset, d2);
    motionX = 0.0;
    motionY = 0.0;
    motionZ = 0.0;
    prevPosX = d;
    prevPosY = d1;
    prevPosZ = d2;
    minecartType = i;
}

const std::string EntityMinecart::getEntityString()
{
    return "Minecart";
}

double EntityMinecart::getMountedYOffset()
{
    return (double)height * 0.0 - 0.30000001192092896;
}

bool EntityMinecart::attackEntityFrom(DamageSource*, int i)
{
    if (worldObj->multiplayerWorld || isDead)
    {
        return true;
    }
    func_41029_h(-func_41030_m());
    func_41028_c(10);
    setBeenAttacked();
    func_41024_b(func_41025_i() + i * 10);
    if (func_41025_i() > 40)
    {
        if (riddenByEntity != nullptr)
        {
            riddenByEntity->mountEntity(this);
        }
        setEntityDead();
        dropItemWithOffset(Item::minecartEmpty->shiftedIndex, 1, 0.0f);
        if (minecartType == 1)
        {
            for (int j = 0; j < getSizeInventory(); j++)
            {
                ItemStack* itemstack = getStackInSlot(j);
                if (itemstack == nullptr)
                {
                    continue;
                }
                float f = rand->nextFloat() * 0.8f + 0.1f;
                float f1 = rand->nextFloat() * 0.8f + 0.1f;
                float f2 = rand->nextFloat() * 0.8f + 0.1f;
                while (itemstack->stackSize > 0)
                {
                    int k = rand->nextInt(21) + 10;
                    if (k > itemstack->stackSize)
                    {
                        k = itemstack->stackSize;
                    }
                    itemstack->stackSize -= k;
                    EntityItem* entityitem = new EntityItem(worldObj, posX + (double)f, posY + (double)f1, posZ + (double)f2, new ItemStack(itemstack->itemID, k, itemstack->getItemDamage()));
                    float f3 = 0.05f;
                    entityitem->motionX = (float)rand->nextGaussian() * f3;
                    entityitem->motionY = (float)rand->nextGaussian() * f3 + 0.2f;
                    entityitem->motionZ = (float)rand->nextGaussian() * f3;
                    worldObj->spawnEntityInWorld(entityitem);
                }
            }
            dropItemWithOffset(Block::chest->blockID, 1, 0.0f);
        }
        else if (minecartType == 2)
        {
            dropItemWithOffset(Block::stoneOvenIdle->blockID, 1, 0.0f);
        }
    }
    return true;
}

void EntityMinecart::performHurtAnimation()
{
    func_41029_h(-func_41030_m());
    func_41028_c(10);
    func_41024_b(func_41025_i() + func_41025_i() * 10);
}

bool EntityMinecart::canBeCollidedWith()
{
    return !isDead;
}

void EntityMinecart::setEntityDead()
{
    for (int i = 0; i < getSizeInventory(); i++)
    {
        ItemStack* itemstack = getStackInSlot(i);
        if (itemstack == nullptr)
        {
            continue;
        }
        float f = rand->nextFloat() * 0.8f + 0.1f;
        float f1 = rand->nextFloat() * 0.8f + 0.1f;
        float f2 = rand->nextFloat() * 0.8f + 0.1f;
        while (itemstack->stackSize > 0)
        {
            int j = rand->nextInt(21) + 10;
            if (j > itemstack->stackSize)
            {
                j = itemstack->stackSize;
            }
            itemstack->stackSize -= j;
            EntityItem* entityitem = new EntityItem(worldObj, posX + (double)f, posY + (double)f1, posZ + (double)f2, new ItemStack(itemstack->itemID, j, itemstack->getItemDamage()));
            float f3 = 0.05f;
            entityitem->motionX = (float)rand->nextGaussian() * f3;
            entityitem->motionY = (float)rand->nextGaussian() * f3 + 0.2f;
            entityitem->motionZ = (float)rand->nextGaussian() * f3;
            worldObj->spawnEntityInWorld(entityitem);
        }
    }
    Entity::setEntityDead();
}

void EntityMinecart::onUpdate()
{
    if (func_41023_l() > 0)
    {
        func_41028_c(func_41023_l() - 1);
    }
    if (func_41025_i() > 0)
    {
        func_41024_b(func_41025_i() - 1);
    }
    if (isMinecartPowered() && rand->nextInt(4) == 0)
    {
        worldObj->spawnParticle("largesmoke", posX, posY + 0.80000000000000004, posZ, 0.0, 0.0, 0.0);
    }
    if (worldObj->multiplayerWorld)
    {
        if (minecartPosRotationIncrements > 0)
        {
            double d = posX + (minecartX - posX) / (double)minecartPosRotationIncrements;
            double d1 = posY + (minecartY - posY) / (double)minecartPosRotationIncrements;
            double d3 = posZ + (minecartZ - posZ) / (double)minecartPosRotationIncrements;
            double d5;
            for (d5 = minecartYaw - (double)rotationYaw; d5 < -180.0; d5 += 360.0)
            {
            }
            for (; d5 >= 180.0; d5 -= 360.0)
            {
            }
            rotationYaw += (float)(d5 / (double)minecartPosRotationIncrements);
            rotationPitch += (float)((minecartPitch - (double)rotationPitch) / (double)minecartPosRotationIncrements);
            minecartPosRotationIncrements--;
            setPosition(d, d1, d3);
            setRotation(rotationYaw, rotationPitch);
        }
        else
        {
            setPosition(posX, posY, posZ);
            setRotation(rotationYaw, rotationPitch);
        }
        return;
    }
    prevPosX = posX;
    prevPosY = posY;
    prevPosZ = posZ;
    motionY -= 0.039999999105930328;
    int i = util::MathHelper::floor_double(posX);
    int j = util::MathHelper::floor_double(posY);
    int k = util::MathHelper::floor_double(posZ);
    if (BlockRail::isRailBlockAt(worldObj, i, j - 1, k))
    {
        j--;
    }
    double d2 = 0.40000000000000002;
    double d4 = 0.0078125;
    int l = worldObj->getBlockId(i, j, k);
    if (BlockRail::isRailBlock(l))
    {
        util::Vec3D* vec3d = func_514_g(posX, posY, posZ);
        int i1 = worldObj->getBlockMetadata(i, j, k);
        posY = (double)j;
        bool flag = false;
        bool flag1 = false;
        if (l == Block::railPowered->blockID)
        {
            flag = (i1 & 8) != 0;
            flag1 = !flag;
        }
        if (((BlockRail*)Block::blocksList[l])->getIsPowered())
        {
            i1 &= 7;
        }
        if (i1 >= 2 && i1 <= 5)
        {
            posY = (double)j + 1;
        }
        if (i1 == 2)
        {
            motionX -= d4;
        }
        if (i1 == 3)
        {
            motionX += d4;
        }
        if (i1 == 4)
        {
            motionZ += d4;
        }
        if (i1 == 5)
        {
            motionZ -= d4;
        }
        const int (*ai)[3] = field_855_j[i1];
        double d9 = (double)(ai[1][0] - ai[0][0]);
        double d10 = (double)(ai[1][2] - ai[0][2]);
        double d11 = std::sqrt(d9 * d9 + d10 * d10);
        double d12 = motionX * d9 + motionZ * d10;
        if (d12 < 0.0)
        {
            d9 = -d9;
            d10 = -d10;
        }
        double d13 = std::sqrt(motionX * motionX + motionZ * motionZ);
        motionX = (d13 * d9) / d11;
        motionZ = (d13 * d10) / d11;
        if (flag1)
        {
            double d16 = std::sqrt(motionX * motionX + motionZ * motionZ);
            if (d16 < 0.029999999999999999)
            {
                motionX *= 0.0;
                motionY *= 0.0;
                motionZ *= 0.0;
            }
            else
            {
                motionX *= 0.5;
                motionY *= 0.0;
                motionZ *= 0.5;
            }
        }
        double d17 = 0.0;
        double d18 = (double)i + 0.5 + (double)ai[0][0] * 0.5;
        double d19 = (double)k + 0.5 + (double)ai[0][2] * 0.5;
        double d20 = (double)i + 0.5 + (double)ai[1][0] * 0.5;
        double d21 = (double)k + 0.5 + (double)ai[1][2] * 0.5;
        d9 = d20 - d18;
        d10 = d21 - d19;
        if (d9 == 0.0)
        {
            posX = (double)i + 0.5;
            d17 = posZ - (double)k;
        }
        else if (d10 == 0.0)
        {
            posZ = (double)k + 0.5;
            d17 = posX - (double)i;
        }
        else
        {
            double d22 = posX - d18;
            double d24 = posZ - d19;
            double d26 = (d22 * d9 + d24 * d10) * 2.0;
            d17 = d26;
        }
        posX = d18 + d9 * d17;
        posZ = d19 + d10 * d17;
        setPosition(posX, posY + (double)yOffset, posZ);
        double d23 = motionX;
        double d25 = motionZ;
        if (riddenByEntity != nullptr)
        {
            d23 *= 0.75;
            d25 *= 0.75;
        }
        if (d23 < -d2)
        {
            d23 = -d2;
        }
        if (d23 > d2)
        {
            d23 = d2;
        }
        if (d25 < -d2)
        {
            d25 = -d2;
        }
        if (d25 > d2)
        {
            d25 = d2;
        }
        moveEntity(d23, 0.0, d25);
        if (ai[0][1] != 0 && util::MathHelper::floor_double(posX) - i == ai[0][0] && util::MathHelper::floor_double(posZ) - k == ai[0][2])
        {
            setPosition(posX, posY + (double)ai[0][1], posZ);
        }
        else if (ai[1][1] != 0 && util::MathHelper::floor_double(posX) - i == ai[1][0] && util::MathHelper::floor_double(posZ) - k == ai[1][2])
        {
            setPosition(posX, posY + (double)ai[1][1], posZ);
        }
        if (riddenByEntity != nullptr)
        {
            motionX *= 0.99699997901916504;
            motionY *= 0.0;
            motionZ *= 0.99699997901916504;
        }
        else
        {
            if (minecartType == 2)
            {
                double d27 = util::MathHelper::sqrt_double(pushX * pushX + pushZ * pushZ);
                if (d27 > 0.01)
                {
                    pushX /= d27;
                    pushZ /= d27;
                    double d29 = 0.040000000000000001;
                    motionX *= 0.80000001192092896;
                    motionY *= 0.0;
                    motionZ *= 0.80000001192092896;
                    motionX += pushX * d29;
                    motionZ += pushZ * d29;
                }
                else
                {
                    motionX *= 0.89999997615814209;
                    motionY *= 0.0;
                    motionZ *= 0.89999997615814209;
                }
            }
            motionX *= 0.95999997854232788;
            motionY *= 0.0;
            motionZ *= 0.95999997854232788;
        }
        util::Vec3D* vec3d1 = func_514_g(posX, posY, posZ);
        if (vec3d1 != nullptr && vec3d != nullptr)
        {
            double d28 = (vec3d->yCoord - vec3d1->yCoord) * 0.050000000000000003;
            double d14 = std::sqrt(motionX * motionX + motionZ * motionZ);
            if (d14 > 0.0)
            {
                motionX = (motionX / d14) * (d14 + d28);
                motionZ = (motionZ / d14) * (d14 + d28);
            }
            setPosition(posX, vec3d1->yCoord, posZ);
        }
        int k1 = util::MathHelper::floor_double(posX);
        int l1 = util::MathHelper::floor_double(posZ);
        if (k1 != i || l1 != k)
        {
            double d15 = std::sqrt(motionX * motionX + motionZ * motionZ);
            motionX = d15 * (double)(k1 - i);
            motionZ = d15 * (double)(l1 - k);
        }
        if (minecartType == 2)
        {
            double d30 = util::MathHelper::sqrt_double(pushX * pushX + pushZ * pushZ);
            if (d30 > 0.01 && motionX * motionX + motionZ * motionZ > 0.001)
            {
                pushX /= d30;
                pushZ /= d30;
                if (pushX * motionX + pushZ * motionZ < 0.0)
                {
                    pushX = 0.0;
                    pushZ = 0.0;
                }
                else
                {
                    pushX = motionX;
                    pushZ = motionZ;
                }
            }
        }
        if (flag)
        {
            double d31 = std::sqrt(motionX * motionX + motionZ * motionZ);
            if (d31 > 0.01)
            {
                double d32 = 0.059999999999999998;
                motionX += (motionX / d31) * d32;
                motionZ += (motionZ / d31) * d32;
            }
            else if (i1 == 1)
            {
                if (worldObj->isBlockNormalCube(i - 1, j, k))
                {
                    motionX = 0.02;
                }
                else if (worldObj->isBlockNormalCube(i + 1, j, k))
                {
                    motionX = -0.02;
                }
            }
            else if (i1 == 0)
            {
                if (worldObj->isBlockNormalCube(i, j, k - 1))
                {
                    motionZ = 0.02;
                }
                else if (worldObj->isBlockNormalCube(i, j, k + 1))
                {
                    motionZ = -0.02;
                }
            }
        }
    }
    else
    {
        if (motionX < -d2)
        {
            motionX = -d2;
        }
        if (motionX > d2)
        {
            motionX = d2;
        }
        if (motionZ < -d2)
        {
            motionZ = -d2;
        }
        if (motionZ > d2)
        {
            motionZ = d2;
        }
        if (onGround)
        {
            motionX *= 0.5;
            motionY *= 0.5;
            motionZ *= 0.5;
        }
        moveEntity(motionX, motionY, motionZ);
        if (!onGround)
        {
            motionX *= 0.94999998807907104;
            motionY *= 0.94999998807907104;
            motionZ *= 0.94999998807907104;
        }
    }
    rotationPitch = 0.0f;
    double d6 = prevPosX - posX;
    double d7 = prevPosZ - posZ;
    if (d6 * d6 + d7 * d7 > 0.001)
    {
        rotationYaw = (float)((std::atan2(d7, d6) * 180.0) / 3.141592653589793);
        if (field_856_i)
        {
            rotationYaw += 180.0f;
        }
    }
    double d8;
    for (d8 = rotationYaw - prevRotationYaw; d8 >= 180.0; d8 -= 360.0)
    {
    }
    for (; d8 < -180.0; d8 += 360.0)
    {
    }
    if (d8 < -170.0 || d8 >= 170.0)
    {
        rotationYaw += 180.0f;
        field_856_i = !field_856_i;
    }
    setRotation(rotationYaw, rotationPitch);
    std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(this, boundingBox->expand(0.20000000298023224, 0.0, 0.20000000298023224));
    if (list.size() > 0)
    {
        for (std::size_t j1 = 0; j1 < list.size(); j1++)
        {
            Entity* entity = list[j1];
            if (entity != riddenByEntity && entity->canBePushed() && dynamic_cast<EntityMinecart*>(entity) != nullptr)
            {
                entity->applyEntityCollision(this);
            }
        }
    }
    if (riddenByEntity != nullptr && riddenByEntity->isDead)
    {
        if (riddenByEntity->ridingEntity == this)
        {
            riddenByEntity->ridingEntity = nullptr;
        }
        riddenByEntity = nullptr;
    }
    if (fuel > 0)
    {
        fuel--;
    }
    if (fuel <= 0)
    {
        pushX = pushZ = 0.0;
    }
    setMinecartPowered(fuel > 0);
}

util::Vec3D* EntityMinecart::func_515_a(double d, double d1, double d2, double d3)
{
    int i = util::MathHelper::floor_double(d);
    int j = util::MathHelper::floor_double(d1);
    int k = util::MathHelper::floor_double(d2);
    if (BlockRail::isRailBlockAt(worldObj, i, j - 1, k))
    {
        j--;
    }
    int l = worldObj->getBlockId(i, j, k);
    if (BlockRail::isRailBlock(l))
    {
        int i1 = worldObj->getBlockMetadata(i, j, k);
        if (((BlockRail*)Block::blocksList[l])->getIsPowered())
        {
            i1 &= 7;
        }
        d1 = (double)j;
        if (i1 >= 2 && i1 <= 5)
        {
            d1 = (double)j + 1;
        }
        const int (*ai)[3] = field_855_j[i1];
        double d4 = (double)(ai[1][0] - ai[0][0]);
        double d5 = (double)(ai[1][2] - ai[0][2]);
        double d6 = std::sqrt(d4 * d4 + d5 * d5);
        d4 /= d6;
        d5 /= d6;
        d += d4 * d3;
        d2 += d5 * d3;
        if (ai[0][1] != 0 && util::MathHelper::floor_double(d) - i == ai[0][0] && util::MathHelper::floor_double(d2) - k == ai[0][2])
        {
            d1 += ai[0][1];
        }
        else if (ai[1][1] != 0 && util::MathHelper::floor_double(d) - i == ai[1][0] && util::MathHelper::floor_double(d2) - k == ai[1][2])
        {
            d1 += ai[1][1];
        }
        return func_514_g(d, d1, d2);
    }
    else
    {
        return nullptr;
    }
}

util::Vec3D* EntityMinecart::func_514_g(double d, double d1, double d2)
{
    int i = util::MathHelper::floor_double(d);
    int j = util::MathHelper::floor_double(d1);
    int k = util::MathHelper::floor_double(d2);
    if (BlockRail::isRailBlockAt(worldObj, i, j - 1, k))
    {
        j--;
    }
    int l = worldObj->getBlockId(i, j, k);
    if (BlockRail::isRailBlock(l))
    {
        int i1 = worldObj->getBlockMetadata(i, j, k);
        d1 = (double)j;
        if (((BlockRail*)Block::blocksList[l])->getIsPowered())
        {
            i1 &= 7;
        }
        if (i1 >= 2 && i1 <= 5)
        {
            d1 = (double)j + 1;
        }
        const int (*ai)[3] = field_855_j[i1];
        double d3 = 0.0;
        double d4 = (double)i + 0.5 + (double)ai[0][0] * 0.5;
        double d5 = (double)j + 0.5 + (double)ai[0][1] * 0.5;
        double d6 = (double)k + 0.5 + (double)ai[0][2] * 0.5;
        double d7 = (double)i + 0.5 + (double)ai[1][0] * 0.5;
        double d8 = (double)j + 0.5 + (double)ai[1][1] * 0.5;
        double d9 = (double)k + 0.5 + (double)ai[1][2] * 0.5;
        double d10 = d7 - d4;
        double d11 = (d8 - d5) * 2.0;
        double d12 = d9 - d6;
        if (d10 == 0.0)
        {
            d = (double)i + 0.5;
            d3 = d2 - (double)k;
        }
        else if (d12 == 0.0)
        {
            d2 = (double)k + 0.5;
            d3 = d - (double)i;
        }
        else
        {
            double d13 = d - d4;
            double d14 = d2 - d6;
            double d15 = (d13 * d10 + d14 * d12) * 2.0;
            d3 = d15;
        }
        d = d4 + d10 * d3;
        d1 = d5 + d11 * d3;
        d2 = d6 + d12 * d3;
        if (d11 < 0.0)
        {
            d1++;
        }
        if (d11 > 0.0)
        {
            d1 += 0.5;
        }
        return util::Vec3D::createVector(d, d1, d2);
    }
    else
    {
        return nullptr;
    }
}

void EntityMinecart::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setInteger("Type", minecartType);
    if (minecartType == 2)
    {
        nbttagcompound->setDouble("PushX", pushX);
        nbttagcompound->setDouble("PushZ", pushZ);
        nbttagcompound->setShort("Fuel", (std::int16_t)fuel);
    }
    else if (minecartType == 1)
    {
        nbt::NBTTagList* nbttaglist = new nbt::NBTTagList();
        for (int i = 0; i < 36; i++)
        {
            if (cargoItems[i] != nullptr)
            {
                nbt::NBTTagCompound* nbttagcompound1 = new nbt::NBTTagCompound();
                nbttagcompound1->setByte("Slot", (std::int8_t)i);
                cargoItems[i]->writeToNBT(nbttagcompound1);
                nbttaglist->setTag(nbttagcompound1);
            }
        }
        nbttagcompound->setTag("Items", nbttaglist);
    }
}

void EntityMinecart::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    minecartType = nbttagcompound->getInteger("Type");
    if (minecartType == 2)
    {
        pushX = nbttagcompound->getDouble("PushX");
        pushZ = nbttagcompound->getDouble("PushZ");
        fuel = nbttagcompound->getShort("Fuel");
    }
    else if (minecartType == 1)
    {
        nbt::NBTTagList* nbttaglist = nbttagcompound->getTagList("Items");
        for (int i = 0; i < 36; i++)
        {
            cargoItems[i] = nullptr;
        }
        for (int i = 0; i < nbttaglist->tagCount(); i++)
        {
            nbt::NBTTagCompound* nbttagcompound1 = (nbt::NBTTagCompound*)nbttaglist->tagAt(i);
            int j = nbttagcompound1->getByte("Slot") & 0xff;
            if (j >= 0 && j < 36)
            {
                cargoItems[j] = ItemStack::loadItemStackFromNBT(nbttagcompound1);
            }
        }
    }
}

float EntityMinecart::getShadowSize()
{
    return 0.0f;
}

void EntityMinecart::applyEntityCollision(Entity* entity)
{
    if (worldObj->multiplayerWorld)
    {
        return;
    }
    if (entity == riddenByEntity)
    {
        return;
    }
    if (dynamic_cast<EntityLiving*>(entity) != nullptr && dynamic_cast<EntityPlayer*>(entity) == nullptr && minecartType == 0 && motionX * motionX + motionZ * motionZ > 0.01 && riddenByEntity == nullptr && entity->ridingEntity == nullptr)
    {
        entity->mountEntity(this);
    }
    double d = entity->posX - posX;
    double d1 = entity->posZ - posZ;
    double d2 = d * d + d1 * d1;
    if (d2 >= 9.9999997473787516E-005)
    {
        d2 = util::MathHelper::sqrt_double(d2);
        d /= d2;
        d1 /= d2;
        double d3 = 1.0 / d2;
        if (d3 > 1.0)
        {
            d3 = 1.0;
        }
        d *= d3;
        d1 *= d3;
        d *= 0.10000000149011612;
        d1 *= 0.10000000149011612;
        d *= 1.0 - entityCollisionReduction;
        d1 *= 1.0 - entityCollisionReduction;
        d *= 0.5;
        d1 *= 0.5;
        if (dynamic_cast<EntityMinecart*>(entity) != nullptr)
        {
            double d4 = entity->posX - posX;
            double d5 = entity->posZ - posZ;
            util::Vec3D* vec3d = util::Vec3D::createVector(d4, 0.0, d5)->normalize();
            util::Vec3D* vec3d1 = util::Vec3D::createVector(util::MathHelper::cos((rotationYaw * 3.141593f) / 180.0f), 0.0, util::MathHelper::sin((rotationYaw * 3.141593f) / 180.0f))->normalize();
            double d6 = std::abs(vec3d->dotProduct(*vec3d1));
            if (d6 < 0.80000001192092896)
            {
                return;
            }
            double d7 = entity->motionX + motionX;
            double d8 = entity->motionZ + motionZ;
            if (((EntityMinecart*)entity)->minecartType == 2 && minecartType != 2)
            {
                motionX *= 0.20000000298023224;
                motionZ *= 0.20000000298023224;
                addVelocity(entity->motionX - d, 0.0, entity->motionZ - d1);
                entity->motionX *= 0.94999998807907104;
                entity->motionZ *= 0.94999998807907104;
            }
            else if (((EntityMinecart*)entity)->minecartType != 2 && minecartType == 2)
            {
                entity->motionX *= 0.20000000298023224;
                entity->motionZ *= 0.20000000298023224;
                entity->addVelocity(motionX + d, 0.0, motionZ + d1);
                motionX *= 0.94999998807907104;
                motionZ *= 0.94999998807907104;
            }
            else
            {
                d7 /= 2.0;
                d8 /= 2.0;
                motionX *= 0.20000000298023224;
                motionZ *= 0.20000000298023224;
                addVelocity(d7 - d, 0.0, d8 - d1);
                entity->motionX *= 0.20000000298023224;
                entity->motionZ *= 0.20000000298023224;
                entity->addVelocity(d7 + d, 0.0, d8 + d1);
            }
        }
        else
        {
            addVelocity(-d, 0.0, -d1);
            entity->addVelocity(d / 4.0, 0.0, d1 / 4.0);
        }
    }
}

int EntityMinecart::getSizeInventory()
{
    return 27;
}

ItemStack* EntityMinecart::getStackInSlot(int i)
{
    return cargoItems[i];
}

ItemStack* EntityMinecart::decrStackSize(int i, int j)
{
    if (cargoItems[i] != nullptr)
    {
        if (cargoItems[i]->stackSize <= j)
        {
            ItemStack* itemstack = cargoItems[i];
            cargoItems[i] = nullptr;
            return itemstack;
        }
        ItemStack* itemstack1 = cargoItems[i]->splitStack(j);
        if (cargoItems[i]->stackSize == 0)
        {
            cargoItems[i] = nullptr;
        }
        return itemstack1;
    }
    else
    {
        return nullptr;
    }
}

void EntityMinecart::setInventorySlotContents(int i, ItemStack* itemstack)
{
    cargoItems[i] = itemstack;
    if (itemstack != nullptr && itemstack->stackSize > getInventoryStackLimit())
    {
        itemstack->stackSize = getInventoryStackLimit();
    }
}

std::string EntityMinecart::getInvName()
{
    return "Minecart";
}

int EntityMinecart::getInventoryStackLimit()
{
    return 64;
}

void EntityMinecart::onInventoryChanged()
{
}

bool EntityMinecart::interact(EntityPlayer* entityplayer)
{
    if (minecartType == 0)
    {
        if (riddenByEntity != nullptr && dynamic_cast<EntityPlayer*>(riddenByEntity) != nullptr && riddenByEntity != entityplayer)
        {
            return true;
        }
        if (!worldObj->multiplayerWorld)
        {
            entityplayer->mountEntity(this);
        }
    }
    else if (minecartType == 1)
    {
        if (!worldObj->multiplayerWorld)
        {
            entityplayer->displayGUIChest(this);
        }
    }
    else if (minecartType == 2)
    {
        ItemStack* itemstack = entityplayer->inventory->getCurrentItem();
        if (itemstack != nullptr && itemstack->itemID == Item::coal->shiftedIndex)
        {
            if (--itemstack->stackSize == 0)
            {
                entityplayer->inventory->setInventorySlotContents(entityplayer->inventory->currentItem, nullptr);
            }
            fuel += 3600;
        }
        pushX = posX - entityplayer->posX;
        pushZ = posZ - entityplayer->posZ;
    }
    return true;
}

void EntityMinecart::setPositionAndRotation2(double d, double d1, double d2, float f, float f1, int i)
{
    minecartX = d;
    minecartY = d1;
    minecartZ = d2;
    minecartYaw = f;
    minecartPitch = f1;
    minecartPosRotationIncrements = i + 2;
    motionX = velocityX;
    motionY = velocityY;
    motionZ = velocityZ;
}

void EntityMinecart::setVelocity(double d, double d1, double d2)
{
    velocityX = motionX = d;
    velocityY = motionY = d1;
    velocityZ = motionZ = d2;
}

bool EntityMinecart::isUseableByPlayer(EntityPlayer* entityplayer)
{
    if (isDead)
    {
        return false;
    }
    return entityplayer->getDistanceSqToEntity(this) <= 64.0;
}

bool EntityMinecart::isMinecartPowered()
{
    return (dataWatcher->getWatchableObjectByte(16) & 1) != 0;
}

void EntityMinecart::setMinecartPowered(bool flag)
{
    if (flag)
    {
        dataWatcher->updateObject(16, (std::int8_t)(dataWatcher->getWatchableObjectByte(16) | 1));
    }
    else
    {
        dataWatcher->updateObject(16, (std::int8_t)(dataWatcher->getWatchableObjectByte(16) & -2));
    }
}

void EntityMinecart::openChest()
{
}

void EntityMinecart::closeChest()
{
}

void EntityMinecart::func_41024_b(int i)
{
    dataWatcher->updateObject(19, (std::int32_t)i);
}

int EntityMinecart::func_41025_i()
{
    return dataWatcher->getWatchableObjectInt(19);
}

void EntityMinecart::func_41028_c(int i)
{
    dataWatcher->updateObject(17, (std::int32_t)i);
}

int EntityMinecart::func_41023_l()
{
    return dataWatcher->getWatchableObjectInt(17);
}

void EntityMinecart::func_41029_h(int i)
{
    dataWatcher->updateObject(18, (std::int32_t)i);
}

int EntityMinecart::func_41030_m()
{
    return dataWatcher->getWatchableObjectInt(18);
}

} // namespace RevisionEngine

