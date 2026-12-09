#include "world/entity/projectile/EntitySmallFireball.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/entity/DamageSource.h"
#include "world/entity/EntityLiving.h"
#include "world/level/World.h"
#include "util/MovingObjectPosition.h"

namespace RevisionEngine
{

using RevisionEngine::util::MovingObjectPosition;

EntitySmallFireball::EntitySmallFireball(World* world) : EntityFireball(world)
{
    setSize(0.3125f, 0.3125f);
}

EntitySmallFireball::EntitySmallFireball(World* world, double d, double d1, double d2, double d3, double d4, double d5) : EntityFireball(world, d, d1, d2, d3, d4, d5)
{
    setSize(0.3125f, 0.3125f);
}

EntitySmallFireball::EntitySmallFireball(World* world, EntityLiving* entityliving, double d, double d1, double d2) : EntityFireball(world, entityliving, d, d1, d2)
{
    setSize(0.3125f, 0.3125f);
}

const std::string EntitySmallFireball::getEntityString()
{
    return "SmallFireball";
}

void EntitySmallFireball::onFireballImpact(MovingObjectPosition* movingobjectposition)
{
    if (!worldObj->multiplayerWorld)
    {
        if (movingobjectposition->entityHit != nullptr)
        {
            if (!movingobjectposition->entityHit->isImmuneToFire() && movingobjectposition->entityHit->attackEntityFrom(DamageSource::causeFireballDamage(this, shootingEntity), 5))
            {
                movingobjectposition->entityHit->setFire(5);
            }
        }
        else
        {
            int i = movingobjectposition->blockX;
            int j = movingobjectposition->blockY;
            int k = movingobjectposition->blockZ;
            switch (movingobjectposition->sideHit)
            {
                case 1:
                    j++;
                    break;
                case 0:
                    j--;
                    break;
                case 2:
                    k--;
                    break;
                case 3:
                    k++;
                    break;
                case 5:
                    i++;
                    break;
                case 4:
                    i--;
                    break;
                default:
                    break;
            }
            if (worldObj->isAirBlock(i, j, k))
            {
                worldObj->setBlockWithNotify(i, j, k, Block::fire->blockID);
            }
        }
        setEntityDead();
    }
}

bool EntitySmallFireball::canBeCollidedWith()
{
    return false;
}

bool EntitySmallFireball::attackEntityFrom(DamageSource*, int)
{
    return false;
}

} // namespace RevisionEngine

