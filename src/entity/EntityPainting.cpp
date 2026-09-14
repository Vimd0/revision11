#include "entity/EntityPainting.h"

#include <string>

#include "entity/DamageSource.h"
#include "entity/EntityItem.h"
#include "item/Item.h"
#include "item/ItemStack.h"
#include "block/Material.h"
#include "world/World.h"
#include "nbt/NBTTagCompound.h"
#include "util/AxisAlignedBB.h"
#include "util/MathHelper.h"

namespace RevisionEngine
{

EntityPainting::EntityPainting(World* world) : Entity(world), tickCounter1(0), direction(0), art(EnumArt::Kebab)
{
    yOffset = 0.0f;
    setSize(0.5f, 0.5f);
}

EntityPainting::EntityPainting(World* world, int x, int y, int z, int dir) : Entity(world), tickCounter1(0), direction(0), art(EnumArt::Kebab)
{
    xPosition = x;
    yPosition = y;
    zPosition = z;
    std::vector<EnumArt> arraylist;
    std::size_t i1 = enumArtAllCount();
    for (std::size_t j1 = 0; j1 < i1; j1++)
    {
        EnumArt enumart = enumArtAll(j1);
        art = enumart;
        func_412_b(dir);
        if (canStay())
        {
            arraylist.push_back(enumart);
        }
    }
    if (arraylist.size() > 0)
    {
        art = arraylist[static_cast<std::size_t>(rand->nextInt(static_cast<int>(arraylist.size())))];
    }
    func_412_b(dir);
}

EntityPainting::EntityPainting(World* world, int x, int y, int z, int dir, const std::string& artTitle) : Entity(world), tickCounter1(0), direction(0), art(EnumArt::Kebab)
{
    xPosition = x;
    yPosition = y;
    zPosition = z;
    std::size_t i1 = enumArtAllCount();
    for (std::size_t j1 = 0; j1 < i1; j1++)
    {
        EnumArt enumart = enumArtAll(j1);
        if (enumArtTitle(enumart) == artTitle)
        {
            art = enumart;
            break;
        }
    }
    func_412_b(dir);
}

const std::string EntityPainting::getEntityString()
{
    return "Painting";
}

void EntityPainting::entityInit()
{
}

int EntityPainting::getDirection() const
{
    return direction;
}

float EntityPainting::func_411_c(int i)
{
    if (i == 32)
    {
        return 0.5f;
    }
    return i != 64 ? 0.0f : 0.5f;
}

void EntityPainting::func_412_b(int i)
{
    direction = i;
    prevRotationYaw = rotationYaw = static_cast<float>(i * 90);
    float f = static_cast<float>(enumArtSizeX(art));
    float f1 = static_cast<float>(enumArtSizeY(art));
    float f2 = static_cast<float>(enumArtSizeX(art));
    if (i == 0 || i == 2)
    {
        f2 = 0.5f;
    }
    else
    {
        f = 0.5f;
    }
    f /= 32.0f;
    f1 /= 32.0f;
    f2 /= 32.0f;
    float f3 = static_cast<float>(xPosition) + 0.5f;
    float f4 = static_cast<float>(yPosition) + 0.5f;
    float f5 = static_cast<float>(zPosition) + 0.5f;
    float f6 = 0.5625f;
    if (i == 0)
    {
        f5 -= f6;
    }
    if (i == 1)
    {
        f3 -= f6;
    }
    if (i == 2)
    {
        f5 += f6;
    }
    if (i == 3)
    {
        f3 += f6;
    }
    if (i == 0)
    {
        f3 -= func_411_c(enumArtSizeX(art));
    }
    if (i == 1)
    {
        f5 += func_411_c(enumArtSizeX(art));
    }
    if (i == 2)
    {
        f3 += func_411_c(enumArtSizeX(art));
    }
    if (i == 3)
    {
        f5 -= func_411_c(enumArtSizeX(art));
    }
    f4 += func_411_c(enumArtSizeY(art));
    setPosition(f3, f4, f5);
    float f7 = -0.00625f;
    boundingBox->setBounds(f3 - f - f7, f4 - f1 - f7, f5 - f2 - f7, f3 + f + f7, f4 + f1 + f7, f5 + f2 + f7);
}

void EntityPainting::onUpdate()
{
    if (tickCounter1++ == 100 && !worldObj->multiplayerWorld)
    {
        tickCounter1 = 0;
        if (!canStay())
        {
            setEntityDead();
            worldObj->spawnEntityInWorld(new EntityItem(worldObj, posX, posY, posZ, new ItemStack(Item::painting)));
        }
    }
}

bool EntityPainting::canStay()
{
    if (worldObj->getCollidingBoundingBoxes(this, boundingBox).size() > 0)
    {
        return false;
    }
    int i = enumArtSizeX(art) / 16;
    int j = enumArtSizeY(art) / 16;
    int k = xPosition;
    int l = yPosition;
    int i1 = zPosition;
    if (direction == 0)
    {
        k = RevisionEngine::util::MathHelper::floor_double(static_cast<double>(posX - static_cast<double>(static_cast<float>(enumArtSizeX(art)) / 32.0f)));
    }
    if (direction == 1)
    {
        i1 = RevisionEngine::util::MathHelper::floor_double(static_cast<double>(posZ - static_cast<double>(static_cast<float>(enumArtSizeX(art)) / 32.0f)));
    }
    if (direction == 2)
    {
        k = RevisionEngine::util::MathHelper::floor_double(static_cast<double>(posX - static_cast<double>(static_cast<float>(enumArtSizeX(art)) / 32.0f)));
    }
    if (direction == 3)
    {
        i1 = RevisionEngine::util::MathHelper::floor_double(static_cast<double>(posZ - static_cast<double>(static_cast<float>(enumArtSizeX(art)) / 32.0f)));
    }
    l = RevisionEngine::util::MathHelper::floor_double(static_cast<double>(posY - static_cast<double>(static_cast<float>(enumArtSizeY(art)) / 32.0f)));
    for (int j1 = 0; j1 < i; j1++)
    {
        for (int k1 = 0; k1 < j; k1++)
        {
            Material* material;
            if (direction == 0 || direction == 2)
            {
                material = worldObj->getBlockMaterial(k + j1, l + k1, zPosition);
            }
            else
            {
                material = worldObj->getBlockMaterial(xPosition, l + k1, i1 + j1);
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
        if (dynamic_cast<EntityPainting*>(list[l1]) != nullptr)
        {
            return false;
        }
    }
    return true;
}

bool EntityPainting::canBeCollidedWith()
{
    return true;
}

bool EntityPainting::attackEntityFrom(DamageSource*, int)
{
    if (!isDead && !worldObj->multiplayerWorld)
    {
        setEntityDead();
        setBeenAttacked();
        worldObj->spawnEntityInWorld(new EntityItem(worldObj, posX, posY, posZ, new ItemStack(Item::painting)));
    }
    return true;
}

void EntityPainting::onStruckByLightning(EntityLightningBolt* bolt)
{
    (void)bolt;
    attackEntityFrom(nullptr, -1);
}

void EntityPainting::moveEntity(double d, double d1, double d2)
{
    if (!worldObj->multiplayerWorld && d * d + d1 * d1 + d2 * d2 > 0.0)
    {
        setEntityDead();
        worldObj->spawnEntityInWorld(new EntityItem(worldObj, posX, posY, posZ, new ItemStack(Item::painting)));
    }
}

void EntityPainting::addVelocity(double d, double d1, double d2)
{
    if (!worldObj->multiplayerWorld && d * d + d1 * d1 + d2 * d2 > 0.0)
    {
        setEntityDead();
        worldObj->spawnEntityInWorld(new EntityItem(worldObj, posX, posY, posZ, new ItemStack(Item::painting)));
    }
}

void EntityPainting::writeEntityToNBT(nbt::NBTTagCompound* nbttagcompound)
{
    nbttagcompound->setByte("Dir", static_cast<std::int8_t>(direction));
    nbttagcompound->setString("Motive", enumArtTitle(art));
    nbttagcompound->setInteger("TileX", xPosition);
    nbttagcompound->setInteger("TileY", yPosition);
    nbttagcompound->setInteger("TileZ", zPosition);
}

void EntityPainting::readEntityFromNBT(nbt::NBTTagCompound* nbttagcompound)
{
    direction = nbttagcompound->getByte("Dir");
    xPosition = nbttagcompound->getInteger("TileX");
    yPosition = nbttagcompound->getInteger("TileY");
    zPosition = nbttagcompound->getInteger("TileZ");
    std::string s = nbttagcompound->getString("Motive");
    std::size_t i = enumArtAllCount();
    for (std::size_t j = 0; j < i; j++)
    {
        EnumArt enumart = enumArtAll(j);
        if (enumArtTitle(enumart) == s)
        {
            art = enumart;
        }
    }
    func_412_b(direction);
}

} // namespace RevisionEngine
