#include "world/item/ItemBoat.h"

#include "world/level/block/Block.h"
#include "world/entity/Entity.h"
#include "world/entity/item/EntityBoat.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/phys/EnumMovingObjectType.h"
#include "world/item/ItemStack.h"
#include "world/entity/player/PlayerCapabilities.h"
#include "world/level/World.h"
#include "world/phys/AxisAlignedBB.h"
#include "util/MathHelper.h"
#include "util/MovingObjectPosition.h"
#include "world/phys/Vec3D.h"

#include <cstddef>

namespace RevisionEngine
{

ItemBoat::ItemBoat(int i) : Item(i)
{
    maxStackSize = 1;
}

ItemStack* ItemBoat::onItemRightClick(ItemStack* itemstack, World* world, EntityPlayer* entityplayer)
{
    float f = 1.0f;
    float f1 = entityplayer->prevRotationPitch + (entityplayer->rotationPitch - entityplayer->prevRotationPitch) * f;
    float f2 = entityplayer->prevRotationYaw + (entityplayer->rotationYaw - entityplayer->prevRotationYaw) * f;
    double d = entityplayer->prevPosX + (entityplayer->posX - entityplayer->prevPosX) * static_cast<double>(f);
    double d1 = (entityplayer->prevPosY + (entityplayer->posY - entityplayer->prevPosY) * static_cast<double>(f) + 1.6200000000000001) - static_cast<double>(entityplayer->yOffset);
    double d2 = entityplayer->prevPosZ + (entityplayer->posZ - entityplayer->prevPosZ) * static_cast<double>(f);
    RevisionEngine::util::Vec3D* vec3d = RevisionEngine::util::Vec3D::createVector(d, d1, d2);
    float f3 = RevisionEngine::util::MathHelper::cos(-f2 * 0.01745329f - 3.141593f);
    float f4 = RevisionEngine::util::MathHelper::sin(-f2 * 0.01745329f - 3.141593f);
    float f5 = -RevisionEngine::util::MathHelper::cos(-f1 * 0.01745329f);
    float f6 = RevisionEngine::util::MathHelper::sin(-f1 * 0.01745329f);
    float f7 = f4 * f5;
    float f8 = f6;
    float f9 = f3 * f5;
    double d3 = 5.0;
    RevisionEngine::util::Vec3D* vec3d1 = vec3d->addVector(static_cast<double>(f7) * d3, static_cast<double>(f8) * d3, static_cast<double>(f9) * d3);
    RevisionEngine::util::MovingObjectPosition* movingobjectposition = world->rayTraceBlocks_do(vec3d, vec3d1, true);
    if (movingobjectposition == nullptr)
    {
        return itemstack;
    }
    RevisionEngine::util::Vec3D* vec3d2 = entityplayer->getLook(f);
    bool flag = false;
    float f10 = 1.0f;
    std::vector<Entity*>& list = world->getEntitiesWithinAABBExcludingEntity(entityplayer, entityplayer->boundingBox->addCoord(vec3d2->xCoord * d3, vec3d2->yCoord * d3, vec3d2->zCoord * d3)->expand(f10, f10, f10));
    for (std::size_t l = 0; l < list.size(); l++)
    {
        Entity* entity = list[l];
        if (!entity->canBeCollidedWith())
        {
            continue;
        }
        float f11 = entity->getCollisionBorderSize();
        RevisionEngine::util::AxisAlignedBB* axisalignedbb = entity->boundingBox->expand(f11, f11, f11);
        if (axisalignedbb->isVecInside(*vec3d))
        {
            flag = true;
        }
    }
    if (flag)
    {
        return itemstack;
    }
    if (movingobjectposition->typeOfHit == RevisionEngine::util::MovingObjectType::Tile)
    {
        int i = movingobjectposition->blockX;
        int j = movingobjectposition->blockY;
        int k = movingobjectposition->blockZ;
        if (!world->multiplayerWorld)
        {
            if (world->getBlockId(i, j, k) == Block::snow->blockID)
            {
                j--;
            }
            world->spawnEntityInWorld(new EntityBoat(world, static_cast<float>(i) + 0.5f, static_cast<float>(j) + 1.0f, static_cast<float>(k) + 0.5f));
        }
        if (!entityplayer->capabilities->depleteBuckets)
        {
            itemstack->stackSize--;
        }
    }
    return itemstack;
}

} // namespace RevisionEngine
