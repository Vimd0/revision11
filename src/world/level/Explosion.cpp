#include "world/level/Explosion.h"

#include "world/level/block/Block.h"
#include "world/level/block/BlockFire.h"
#include "world/entity/DamageSource.h"
#include "world/entity/Entity.h"
#include "world/level/World.h"

#include "world/phys/AxisAlignedBB.h"
#include "util/EnvironmentMode.h"
#include "util/MathHelper.h"
#include "util/Random.h"
#include "world/phys/Vec3D.h"

#include <cmath>
#include <cstddef>
#include <vector>

namespace RevisionEngine
{

using RevisionEngine::util::AxisAlignedBB;
using RevisionEngine::util::MathHelper;
using RevisionEngine::util::Random;
using RevisionEngine::util::Vec3D;

Explosion::Explosion(World* world, Entity* entity, double d, double d1, double d2, float f) : isFlaming(false), explosionRNG(new Random()), worldObj(world), explosionX(d), explosionY(d1), explosionZ(d2), exploder(entity), explosionSize(f)
{
}

Explosion::~Explosion()
{
    delete explosionRNG;
}

void Explosion::doExplosionA()
{
    float f = explosionSize;
    int i = 16;
    for (int j = 0; j < i; j++)
    {
        for (int l = 0; l < i; l++)
        {
            // Java: label0 sits on this loop; `continue label0` inside the
            // ray march below ends it once the ray's energy is spent.
            for (int j1 = 0; j1 < i; j1++)
            {
                if (j != 0 && j != i - 1 && l != 0 && l != i - 1 && j1 != 0 && j1 != i - 1)
                {
                    continue;
                }
                double d = ((float)j / ((float)i - 1.0f)) * 2.0f - 1.0f;
                double d1 = ((float)l / ((float)i - 1.0f)) * 2.0f - 1.0f;
                double d2 = ((float)j1 / ((float)i - 1.0f)) * 2.0f - 1.0f;
                // Java uses Math.sqrt here (double precision), unlike the
                // MathHelper.sqrt_double calls further down.
                double d3 = std::sqrt(d * d + d1 * d1 + d2 * d2);
                d /= d3;
                d1 /= d3;
                d2 /= d3;
                float f1 = explosionSize * (0.7f + worldObj->rand->nextFloat() * 0.6f);
                double d5 = explosionX;
                double d7 = explosionY;
                double d9 = explosionZ;
                float f2 = 0.3f;
                while (f1 > 0.0f)
                {
                    int l2 = MathHelper::floor_double(d5);
                    int i3 = MathHelper::floor_double(d7);
                    int j3 = MathHelper::floor_double(d9);
                    int k3 = worldObj->getBlockId(l2, i3, j3);
                    if (k3 > 0)
                    {
                        f1 -= (Block::blocksList[static_cast<std::size_t>(k3)]->getExplosionResistance(exploder) + 0.3f) * f2;
                    }
                    if (f1 > 0.0f)
                    {
                        destroyedBlockPositions.insert(ChunkPosition(l2, i3, j3));
                    }
                    d5 += d * static_cast<double>(f2);
                    d7 += d1 * static_cast<double>(f2);
                    d9 += d2 * static_cast<double>(f2);
                    f1 -= f2 * 0.75f;
                }
            }
        }
    }

    explosionSize *= 2.0f;
    int k = MathHelper::floor_double(explosionX - static_cast<double>(explosionSize) - 1.0);
    int i1 = MathHelper::floor_double(explosionX + static_cast<double>(explosionSize) + 1.0);
    int k1 = MathHelper::floor_double(explosionY - static_cast<double>(explosionSize) - 1.0);
    int l1 = MathHelper::floor_double(explosionY + static_cast<double>(explosionSize) + 1.0);
    int i2 = MathHelper::floor_double(explosionZ - static_cast<double>(explosionSize) - 1.0);
    int j2 = MathHelper::floor_double(explosionZ + static_cast<double>(explosionSize) + 1.0);
    std::vector<Entity*>& list = worldObj->getEntitiesWithinAABBExcludingEntity(exploder, AxisAlignedBB::getBoundingBoxFromPool(k, k1, i2, i1, l1, j2));
    Vec3D* vec3d = Vec3D::createVector(explosionX, explosionY, explosionZ);
    for (std::size_t k2 = 0; k2 < list.size(); k2++)
    {
        Entity* entity = list[k2];
        double d4 = entity->getDistance(explosionX, explosionY, explosionZ) / static_cast<double>(explosionSize);
        if (d4 <= 1.0)
        {
            double d6 = entity->posX - explosionX;
            double d8 = entity->posY - explosionY;
            double d10 = entity->posZ - explosionZ;
            double d11 = MathHelper::sqrt_double(d6 * d6 + d8 * d8 + d10 * d10);
            if (d11 > 0.0)
            {
                d6 /= d11;
                d8 /= d11;
                d10 /= d11;
            }
            double d12 = worldObj->func_675_a(vec3d, entity->boundingBox);
            double d13 = (1.0 - d4) * d12;
            entity->attackEntityFrom(DamageSource::explosion, static_cast<int>(((d13 * d13 + d13) / 2.0) * 8.0 * static_cast<double>(explosionSize) + 1.0));
            double d14 = d13;
            entity->motionX += d6 * d14;
            entity->motionY += d8 * d14;
            entity->motionZ += d10 * d14;
        }
    }

    explosionSize = f;
    // Java: ArrayList arraylist = new ArrayList(); arraylist.addAll(destroyedBlockPositions);
    // — an unused local snapshot left over in the original source; no effect.
}

void Explosion::doExplosionB(bool flag)
{
    const bool pocket = util::EnvironmentMode::isPocket();
    const bool beta = util::EnvironmentMode::isBeta();
    // Beta and Pocket use the older explosion sound and omit
    // the large "misc/explosion" particle burst entirely.
    worldObj->playSoundEffect(explosionX, explosionY, explosionZ, (beta || pocket) ? "random.old_explode" : "random.explode", 4.0f, (1.0f + (worldObj->rand->nextFloat() - worldObj->rand->nextFloat()) * 0.2f) * 0.7f);
    if (!pocket && !beta)
    {
        worldObj->spawnParticle("hugeexplosion", explosionX, explosionY, explosionZ, 0.0, 0.0, 0.0);
    }
    std::vector<ChunkPosition> arraylist(destroyedBlockPositions.begin(), destroyedBlockPositions.end());
    int particleSlot = 0;
    for (int i = static_cast<int>(arraylist.size()) - 1; i >= 0; i--)
    {
        ChunkPosition chunkposition = arraylist[i];
        int k = chunkposition.x;
        int i1 = chunkposition.y;
        int k1 = chunkposition.z;
        int i2 = worldObj->getBlockId(k, i1, k1);
        const int currentParticleSlot = particleSlot++;
        // Pocket only emits an explode/smoke pair for every eighth block.
        if (flag && (!pocket || (currentParticleSlot & 7) == 0))
        {
            double d = static_cast<float>(k) + worldObj->rand->nextFloat();
            double d1 = static_cast<float>(i1) + worldObj->rand->nextFloat();
            double d2 = static_cast<float>(k1) + worldObj->rand->nextFloat();
            double d3 = d - explosionX;
            double d4 = d1 - explosionY;
            double d5 = d2 - explosionZ;
            double d6 = MathHelper::sqrt_double(d3 * d3 + d4 * d4 + d5 * d5);
            d3 /= d6;
            d4 /= d6;
            d5 /= d6;
            double d7 = 0.5 / (d6 / static_cast<double>(explosionSize) + 0.10000000000000001);
            d7 *= worldObj->rand->nextFloat() * worldObj->rand->nextFloat() + 0.3f;
            d3 *= d7;
            d4 *= d7;
            d5 *= d7;
            worldObj->spawnParticle("explode", (d + explosionX * 1.0) / 2.0, (d1 + explosionY * 1.0) / 2.0, (d2 + explosionZ * 1.0) / 2.0, d3, d4, d5);
            worldObj->spawnParticle("smoke", d, d1, d2, d3, d4, d5);
        }
        if (i2 > 0)
        {
            Block::blocksList[static_cast<std::size_t>(i2)]->dropBlockAsItemWithChance(worldObj, k, i1, k1, worldObj->getBlockMetadata(k, i1, k1), 0.3f, 0);
            worldObj->setBlockWithNotify(k, i1, k1, 0);
            Block::blocksList[static_cast<std::size_t>(i2)]->onBlockDestroyedByExplosion(worldObj, k, i1, k1);
        }
    }

    if (isFlaming)
    {
        for (int j = static_cast<int>(arraylist.size()) - 1; j >= 0; j--)
        {
            ChunkPosition chunkposition1 = arraylist[j];
            int l = chunkposition1.x;
            int j1 = chunkposition1.y;
            int l1 = chunkposition1.z;
            int j2 = worldObj->getBlockId(l, j1, l1);
            int k2 = worldObj->getBlockId(l, j1 - 1, l1);
            if (j2 == 0 && Block::opaqueCubeLookup[static_cast<std::size_t>(k2)] && explosionRNG->nextInt(3) == 0)
            {
                worldObj->setBlockWithNotify(l, j1, l1, Block::fire->blockID);
            }
        }
    }
}

} // namespace RevisionEngine
