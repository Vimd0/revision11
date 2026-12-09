#include "world/level/levelgen/structure/ComponentStrongholdPortalRoom.h"

#include "world/level/block/Block.h"
#include "world/level/levelgen/structure/ComponentStrongholdStairs2.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructureStrongholdPieces.h"
#include "world/level/block/entity/TileEntityMobSpawner.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

const int ComponentStrongholdPortalRoom::pieceClassTag = 0;

ComponentStrongholdPortalRoom::ComponentStrongholdPortalRoom(int i, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox, int j) : ComponentStronghold(i), field_40015_a(false)
{
    (void)random;
    coordBaseMode = j;
    boundingBox = structureboundingbox;
}

void ComponentStrongholdPortalRoom::buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random)
{
    (void)list;
    (void)random;
    if (structurecomponent != nullptr)
    {
        static_cast<ComponentStrongholdStairs2*>(structurecomponent)->field_40009_b = this;
    }
}

ComponentStronghold* ComponentStrongholdPortalRoom::func_40014_a(std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random, int i, int j, int k, int l, int i1)
{
    StructureBoundingBox structureboundingbox = StructureBoundingBox::getComponentToAddBoundingBox(i, j, k, -4, -1, 0, 11, 8, 16, l);
    if (!canStrongholdGoDeeper(structureboundingbox) || StructureComponent::getIntersectingStructureComponent(list, structureboundingbox) != nullptr)
    {
        return nullptr;
    }
    else
    {
        return new ComponentStrongholdPortalRoom(i1, random, structureboundingbox, l);
    }
}

bool ComponentStrongholdPortalRoom::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    fillWithRandomizedBlocks(world, structureboundingbox, 0, 0, 0, 10, 7, 15, false, random, StructureStrongholdPieces::getStrongholdStones());
    placeDoor(world, random, structureboundingbox, EnumDoor::GRATES, 4, 1, 0);
    int byte0 = 6;
    fillWithRandomizedBlocks(world, structureboundingbox, 1, byte0, 1, 1, byte0, 14, false, random, StructureStrongholdPieces::getStrongholdStones());
    fillWithRandomizedBlocks(world, structureboundingbox, 9, byte0, 1, 9, byte0, 14, false, random, StructureStrongholdPieces::getStrongholdStones());
    fillWithRandomizedBlocks(world, structureboundingbox, 2, byte0, 1, 8, byte0, 2, false, random, StructureStrongholdPieces::getStrongholdStones());
    fillWithRandomizedBlocks(world, structureboundingbox, 2, byte0, 14, 8, byte0, 14, false, random, StructureStrongholdPieces::getStrongholdStones());
    fillWithRandomizedBlocks(world, structureboundingbox, 1, 1, 1, 2, 1, 4, false, random, StructureStrongholdPieces::getStrongholdStones());
    fillWithRandomizedBlocks(world, structureboundingbox, 8, 1, 1, 9, 1, 4, false, random, StructureStrongholdPieces::getStrongholdStones());
    fillWithBlocks(world, structureboundingbox, 1, 1, 1, 1, 1, 3, Block::lavaMoving->blockID, Block::lavaMoving->blockID, false);
    fillWithBlocks(world, structureboundingbox, 9, 1, 1, 9, 1, 3, Block::lavaMoving->blockID, Block::lavaMoving->blockID, false);
    fillWithRandomizedBlocks(world, structureboundingbox, 3, 1, 8, 7, 1, 12, false, random, StructureStrongholdPieces::getStrongholdStones());
    fillWithBlocks(world, structureboundingbox, 4, 1, 9, 6, 1, 11, Block::lavaMoving->blockID, Block::lavaMoving->blockID, false);
    for (int j = 3; j < 14; j += 2)
    {
        fillWithBlocks(world, structureboundingbox, 0, 3, j, 0, 4, j, Block::fenceIron->blockID, Block::fenceIron->blockID, false);
        fillWithBlocks(world, structureboundingbox, 10, 3, j, 10, 4, j, Block::fenceIron->blockID, Block::fenceIron->blockID, false);
    }

    for (int k = 2; k < 9; k += 2)
    {
        fillWithBlocks(world, structureboundingbox, k, 3, 15, k, 4, 15, Block::fenceIron->blockID, Block::fenceIron->blockID, false);
    }

    int l = getMetadataWithOffset(Block::stairsStoneBrickSmooth->blockID, 3);
    fillWithRandomizedBlocks(world, structureboundingbox, 4, 1, 5, 6, 1, 7, false, random, StructureStrongholdPieces::getStrongholdStones());
    fillWithRandomizedBlocks(world, structureboundingbox, 4, 2, 6, 6, 2, 7, false, random, StructureStrongholdPieces::getStrongholdStones());
    fillWithRandomizedBlocks(world, structureboundingbox, 4, 3, 7, 6, 3, 7, false, random, StructureStrongholdPieces::getStrongholdStones());
    for (int i1 = 4; i1 <= 6; i1++)
    {
        placeBlockAtCurrentPosition(world, Block::stairsStoneBrickSmooth->blockID, l, i1, 1, 4, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stairsStoneBrickSmooth->blockID, l, i1, 2, 5, structureboundingbox);
        placeBlockAtCurrentPosition(world, Block::stairsStoneBrickSmooth->blockID, l, i1, 3, 6, structureboundingbox);
    }

    int byte1 = 2;
    int byte2 = 0;
    int byte3 = 3;
    int byte4 = 1;
    switch (coordBaseMode)
    {
        case 0:
            byte1 = 0;
            byte2 = 2;
            break;

        case 3:
            byte1 = 3;
            byte2 = 1;
            byte3 = 0;
            byte4 = 2;
            break;

        case 1:
            byte1 = 1;
            byte2 = 3;
            byte3 = 0;
            byte4 = 2;
            break;
    }
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte1 + (random.nextFloat() <= 0.9f ? 0 : 4), 4, 3, 8, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte1 + (random.nextFloat() <= 0.9f ? 0 : 4), 5, 3, 8, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte1 + (random.nextFloat() <= 0.9f ? 0 : 4), 6, 3, 8, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte2 + (random.nextFloat() <= 0.9f ? 0 : 4), 4, 3, 12, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte2 + (random.nextFloat() <= 0.9f ? 0 : 4), 5, 3, 12, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte2 + (random.nextFloat() <= 0.9f ? 0 : 4), 6, 3, 12, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte3 + (random.nextFloat() <= 0.9f ? 0 : 4), 3, 3, 9, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte3 + (random.nextFloat() <= 0.9f ? 0 : 4), 3, 3, 10, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte3 + (random.nextFloat() <= 0.9f ? 0 : 4), 3, 3, 11, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte4 + (random.nextFloat() <= 0.9f ? 0 : 4), 7, 3, 9, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte4 + (random.nextFloat() <= 0.9f ? 0 : 4), 7, 3, 10, structureboundingbox);
    placeBlockAtCurrentPosition(world, Block::endPortalFrame->blockID, byte4 + (random.nextFloat() <= 0.9f ? 0 : 4), 7, 3, 11, structureboundingbox);
    if (!field_40015_a)
    {
        int i = getYWithOffset(3);
        int j1 = getXWithOffset(5, 6);
        int k1 = getZWithOffset(5, 6);
        if (structureboundingbox.isVecInside(j1, i, k1))
        {
            field_40015_a = true;
            world->setBlockWithNotify(j1, i, k1, Block::mobSpawner->blockID);
            TileEntityMobSpawner* tileentitymobspawner = static_cast<TileEntityMobSpawner*>(world->getBlockTileEntity(j1, i, k1));
            if (tileentitymobspawner != nullptr)
            {
                tileentitymobspawner->setMobID("Silverfish");
            }
        }
    }
    return true;
}

} // namespace RevisionEngine
