#include "world/level/levelgen/structure/ComponentVillagePathGen.h"

#include <algorithm>

#include "world/level/block/Block.h"
#include "world/entity/EntityVillager.h"
#include "world/level/levelgen/structure/ComponentVillageStartPiece.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureComponent.h"
#include "world/level/levelgen/structure/StructureVillagePieces.h"
#include "world/level/World.h"
#include "util/MathHelper.h"
#include "util/Random.h"

namespace RevisionEngine
{

ComponentVillagePathGen::ComponentVillagePathGen(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentVillageRoadPiece(i), averageGroundLevel(0), rolledForVillager(false)
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
    averageGroundLevel = std::max(structureboundingbox.getXSize(), structureboundingbox.getZSize());
}

void ComponentVillagePathGen::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    bool flag = false;
    for (int i = random.nextInt(5); i < averageGroundLevel - 8; i += 2 + random.nextInt(5))
    {
        StructureComponent* structurecomponent1 = func_35077_a(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, 0, i);
        if (structurecomponent1 != nullptr)
        {
            i += std::max(structurecomponent1->getBoundingBox().getXSize(), structurecomponent1->getBoundingBox().getZSize());
            flag = true;
        }
    }

    for (int j = random.nextInt(5); j < averageGroundLevel - 8; j += 2 + random.nextInt(5))
    {
        StructureComponent* structurecomponent2 = func_35076_b(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, 0, j);
        if (structurecomponent2 != nullptr)
        {
            j += std::max(structurecomponent2->getBoundingBox().getXSize(), structurecomponent2->getBoundingBox().getZSize());
            flag = true;
        }
    }

    if (flag && random.nextInt(3) > 0)
    {
        switch (coordBaseMode)
        {
            case 2:
                StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.minX - 1, boundingBox.minY, boundingBox.minZ, 1, getComponentType());
                break;

            case 0:
                StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.minX - 1, boundingBox.minY, boundingBox.maxZ - 2, 1, getComponentType());
                break;

            case 3:
                StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.maxX - 2, boundingBox.minY, boundingBox.minZ - 1, 2, getComponentType());
                break;

            case 1:
                StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.minX, boundingBox.minY, boundingBox.minZ - 1, 2, getComponentType());
                break;
        }
    }
    if (flag && random.nextInt(3) > 0)
    {
        switch (coordBaseMode)
        {
            case 2:
                StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.maxX + 1, boundingBox.minY, boundingBox.minZ, 3, getComponentType());
                break;

            case 0:
                StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.maxX + 1, boundingBox.minY, boundingBox.maxZ - 2, 3, getComponentType());
                break;

            case 3:
                StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.maxX - 2, boundingBox.minY, boundingBox.maxZ + 1, 0, getComponentType());
                break;

            case 1:
                StructureVillagePieces::getNextStructureComponentVillagePath(dynamic_cast<ComponentVillageStartPiece*>(structurecomponent), list, random, boundingBox.minX, boundingBox.minY, boundingBox.maxZ + 1, 0, getComponentType());
                break;
        }
    }
}

StructureBoundingBox* ComponentVillagePathGen::func_35087_a(ComponentVillageStartPiece* componentvillagestartpiece, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l)
{
    (void)componentvillagestartpiece;
    for (int i1 = 7 * RevisionEngine::util::MathHelper::getRandomIntegerInRange(random, 3, 5); i1 >= 7; i1 -= 7)
    {
        StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, 0, 0, 0, 3, 3, i1, l);
        if (StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) == nullptr)
        {
            return new StructureBoundingBox(structureboundingbox);
        }
    }

    return nullptr;
}

bool ComponentVillagePathGen::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    for (int i = boundingBox.minX; i <= boundingBox.maxX; i++)
    {
        for (int j = boundingBox.minZ; j <= boundingBox.maxZ; j++)
        {
            if (structureboundingbox.isVecInside(i, 64, j))
            {
                int k = world->getTopSolidOrLiquidBlock(i, j) - 1;
                world->setBlock(i, k, j, Block::gravel->blockID);
            }
        }
    }

    // Custom feature: one in six village path pieces spawns a villager
    // (profession -1, the otherwise-unused default texture) at a random
    // spot on its gravel. addComponentParts runs once per intersecting chunk, so
    // a member flag keeps the roll to a single 1/6 chance per piece.
    if (!rolledForVillager)
    {
        rolledForVillager = true;
        if (random.nextInt(6) == 0)
        {
            int i = boundingBox.minX + random.nextInt(boundingBox.getXSize());
            int k = boundingBox.minZ + random.nextInt(boundingBox.getZSize());
            if (structureboundingbox.isVecInside(i, 64, k))
            {
                int j = world->getTopSolidOrLiquidBlock(i, k);
                EntityVillager* entityvillager = new EntityVillager(world, -1);
                entityvillager->setLocationAndAngles(i + 0.5, j, k + 0.5, 0.0f, 0.0f);
                world->spawnEntityInWorld(entityvillager);
            }
        }
    }

    return true;
}

} // namespace RevisionEngine
