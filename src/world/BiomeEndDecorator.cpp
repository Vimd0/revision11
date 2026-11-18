#include "world/BiomeEndDecorator.h"

#include "world/BiomeGenBase.h"
#include "block/Block.h"
#include "entity/Entity.h"
#include "entity/EntityDragon.h"
#include "world/World.h"
#include "world/WorldGenPocket.h"
#include "world/WorldGenSpikes.h"
#include "util/Random.h"

#include <cmath>
#include <vector>

namespace RevisionEngine
{

BiomeEndDecorator::BiomeEndDecorator(BiomeGenBase* biomegenbase) : BiomeDecorator(biomegenbase), endHighestY(0)
{
    spikeGen = new WorldGenSpikes(Block::whiteStone->blockID);
    pocketRandom = nullptr;
}

void BiomeEndDecorator::decoratePocket(World* world, PocketRandom& random, int i, int j)
{
    if (currentWorld != nullptr)
    {
        return;
    }
    currentWorld = world;
    pocketRandom = &random;
    chunk_X = i;
    chunk_Z = j;
    decorate();
    currentWorld = nullptr;
    pocketRandom = nullptr;
}

void BiomeEndDecorator::placeEndPodium()
{
    World* world = currentWorld;
    int y = world->worldHeight / 2;
    int r = 4;
    for (int yy = y - 1; yy <= y + 32; ++yy)
    {
        for (int xx = 0 - r; xx <= r; ++xx)
        {
            for (int zz = 0 - r; zz <= r; ++zz)
            {
                double d = std::sqrt(static_cast<double>(xx * xx + zz * zz));
                if (d <= static_cast<double>(r) - 0.5)
                {
                    if (yy < y)
                    {
                        if (d <= static_cast<double>(r - 1) - 0.5)
                        {
                            world->setBlockWithNotify(xx, yy, zz, Block::bedrock->blockID);
                        }
                    }
                    else if (yy > y)
                    {
                        world->setBlockWithNotify(xx, yy, zz, 0);
                    }
                    else if (d > static_cast<double>(r - 1) - 0.5)
                    {
                        world->setBlockWithNotify(xx, yy, zz, Block::bedrock->blockID);
                    }
                }
            }
        }
    }

    world->setBlockWithNotify(0, y + 0, 0, Block::bedrock->blockID);
    world->setBlockWithNotify(0, y + 1, 0, Block::bedrock->blockID);
    world->setBlockWithNotify(0, y + 2, 0, Block::bedrock->blockID);
    world->setBlockWithNotify(-1, y + 2, 0, Block::torchWood->blockID);
    world->setBlockWithNotify(1, y + 2, 0, Block::torchWood->blockID);
    world->setBlockWithNotify(0, y + 2, -1, Block::torchWood->blockID);
    world->setBlockWithNotify(0, y + 2, 1, Block::torchWood->blockID);
    world->setBlockWithNotify(0, y + 3, 0, Block::bedrock->blockID);

    // The podium can be left floating above the island; fill the gap with
    // end stone, matching the console podium feature.
    for (int yy = y - 5; yy < y - 1; ++yy)
    {
        for (int xx = -(r - 1); xx <= r - 1; ++xx)
        {
            for (int zz = -(r - 1); zz <= r - 1; ++zz)
            {
                if (world->getBlockId(xx, yy, zz) == 0)
                {
                    world->setBlockWithNotify(xx, yy, zz, Block::whiteStone->blockID);
                }
            }
        }
    }
}

void BiomeEndDecorator::decorate()
{
    // The End has no ores.
    int chunkTop = currentWorld->getTopSolidOrLiquidBlock(chunk_X + 8, chunk_Z + 8);
    if (chunkTop > endHighestY)
    {
        endHighestY = chunkTop;
    }

    // Console places eight fixed pillars in a ring of radius 40, with heights
    // increasing by three blocks and iron bars caging the two tallest crystals.
    struct SpikePlacement
    {
        int chunkX;
        int chunkZ;
        int x;
        int z;
        int radius;
    };
    static const SpikePlacement spikes[8] =
    {
        { 32, -16,  40,   0, 2},
        { 16,  16,  28,  28, 2},
        {-16,  32,   0,  40, 2},
        {-32,  16, -28,  28, 3},
        {-48, -16, -40,   0, 3},
        {-32, -32, -28, -28, 3},
        {-16, -48,   0, -40, 4},
        { 16, -32,  28, -28, 4}
    };
    for (int i = 0; i < 8; ++i)
    {
        if (chunk_X == spikes[i].chunkX && chunk_Z == spikes[i].chunkZ)
        {
            // The console starts every spike at the highest processed terrain height, 
            // not at the local column top; the generator fills any gap below the spike with obsidian.
            int y = endHighestY;
            int localTop = currentWorld->getTopSolidOrLiquidBlock(spikes[i].x, spikes[i].z);
            if (localTop > y)
            {
                y = localTop;
            }
            if (pocketRandom != nullptr)
            {
                spikeGen->generateWithIndexYaw(currentWorld, pocketRandom->nextFloat() * 360.0f, spikes[i].x, y, spikes[i].z, i, spikes[i].radius);
            }
            else
            {
                spikeGen->generateWithIndex(currentWorld, *randomGenerator, spikes[i].x, y, spikes[i].z, i, spikes[i].radius);
            }
        }
    }

    // The podium spans the origin, so generate it from the (-1, -1) chunk
    // once the surrounding chunks are available.
    if (chunk_X == -16 && chunk_Z == -16)
    {
        placeEndPodium();
    }

    if (chunk_X == 0 && chunk_Z == 0)
    {
        // Spawn the dragon only when the End is first generated; if a dragon
        // already exists (loaded back from the saved DIM1 world), leave it in
        // place so the fight survives leaving and re-entering the dimension.
        bool dragonExists = false;
        std::vector<Entity*>& entities = currentWorld->getLoadedEntityList();
        for (Entity* entity : entities)
        {
            if (dynamic_cast<EntityDragon*>(entity) != nullptr)
            {
                dragonExists = true;
                break;
            }
        }
        if (!dragonExists)
        {
            EntityDragon* entitydragon = new EntityDragon(currentWorld);
            const float yaw = pocketRandom != nullptr ? pocketRandom->nextFloat() * 360.0f : randomGenerator->nextFloat() * 360.0f;
            entitydragon->setLocationAndAngles(0.0, 128.0, 0.0, yaw, 0.0f);
            currentWorld->spawnEntityInWorld(entitydragon);
        }
    }
}

} // namespace RevisionEngine
