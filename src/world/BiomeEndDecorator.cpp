#include "world/BiomeEndDecorator.h"

#include "world/BiomeGenBase.h"
#include "block/Block.h"
#include "entity/Entity.h"
#include "entity/EntityDragon.h"
#include "world/World.h"
#include "world/WorldGenSpikes.h"
#include "util/Random.h"

#include <vector>

namespace RevisionEngine
{

BiomeEndDecorator::BiomeEndDecorator(BiomeGenBase* biomegenbase) : BiomeDecorator(biomegenbase)
{
    spikeGen = new WorldGenSpikes(Block::whiteStone->blockID);
}

void BiomeEndDecorator::decorate()
{
    generateOres();
    if (randomGenerator->nextInt(5) == 0)
    {
        int i = chunk_X + randomGenerator->nextInt(16) + 8;
        int j = chunk_Z + randomGenerator->nextInt(16) + 8;
        int k = currentWorld->getTopSolidOrLiquidBlock(i, j);
        if (k <= 0)
        {
            // Java decompile quirk: empty 'if (k <= 0);' statement preserved.
        }
        spikeGen->generate(currentWorld, *randomGenerator, i, k, j);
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
            entitydragon->setLocationAndAngles(0.0, 128.0, 0.0, randomGenerator->nextFloat() * 360.0f, 0.0f);
            currentWorld->spawnEntityInWorld(entitydragon);
        }
    }
}

} // namespace RevisionEngine
