#include "world/level/levelgen/structure/ScatteredFeaturePieces.h"

#include <algorithm>
#include <vector>

#include "world/level/block/Block.h"
#include "world/item/Item.h"
#include "world/level/levelgen/structure/StructureBoundingBox.h"
#include "world/level/levelgen/structure/StructurePieceTreasure.h"
#include "world/level/World.h"
#include "util/Random.h"

namespace RevisionEngine
{

ScatteredFeaturePiece::ScatteredFeaturePiece(RevisionEngine::util::Random& random, int west, int floor, int north, int width, int height, int depth) : StructureComponent(0), width(width), height(height), depth(depth), heightPosition(-1)
{
    coordBaseMode = random.nextInt(4);
    switch (coordBaseMode)
    {
        case 0:
        case 2:
            boundingBox = StructureBoundingBox(west, floor, north, west + width - 1, floor + height - 1, north + depth - 1);
            break;
        default:
            boundingBox = StructureBoundingBox(west, floor, north, west + depth - 1, floor + height - 1, north + width - 1);
            break;
    }
}

bool ScatteredFeaturePiece::updateAverageGroundHeight(World* world, StructureBoundingBox& chunkBB, int offset)
{
    if (heightPosition >= 0)
    {
        return true;
    }

    int total = 0;
    int count = 0;
    for (int z = boundingBox.minZ; z <= boundingBox.maxZ; z++)
    {
        for (int x = boundingBox.minX; x <= boundingBox.maxX; x++)
        {
            if (chunkBB.isVecInside(x, 64, z))
            {
                total += std::max(world->getTopSolidOrLiquidBlock(x, z), 64);
                count++;
            }
        }
    }

    if (count == 0)
    {
        return false;
    }
    heightPosition = total / count;
    boundingBox.offset(0, heightPosition - boundingBox.minY + offset, 0);
    return true;
}

void ScatteredFeaturePiece::placeBlock(World* world, int blockId, int metadata, int x, int y, int z, StructureBoundingBox& chunkBB)
{
    placeBlockAtCurrentPosition(world, blockId, metadata, x, y, z, chunkBB);
}

void ScatteredFeaturePiece::generateBox(World* world, StructureBoundingBox& chunkBB, int x0, int y0, int z0, int x1, int y1, int z1, int edgeId, int fillId, bool skipAir)
{
    generateBox(world, chunkBB, x0, y0, z0, x1, y1, z1, edgeId, 0, fillId, 0, skipAir);
}

void ScatteredFeaturePiece::generateBox(World* world, StructureBoundingBox& chunkBB, int x0, int y0, int z0, int x1, int y1, int z1, int edgeId, int edgeMetadata, int fillId, int fillMetadata, bool skipAir)
{
    for (int y = y0; y <= y1; y++)
    {
        for (int x = x0; x <= x1; x++)
        {
            for (int z = z0; z <= z1; z++)
            {
                if (skipAir && getBlockIdAtCurrentPosition(world, x, y, z, chunkBB) == 0)
                {
                    continue;
                }
                if (x == x0 || x == x1 || y == y0 || y == y1 || z == z0 || z == z1)
                {
                    placeBlockAtCurrentPosition(world, edgeId, edgeMetadata, x, y, z, chunkBB);
                }
                else
                {
                    placeBlockAtCurrentPosition(world, fillId, fillMetadata, x, y, z, chunkBB);
                }
            }
        }
    }
}

void ScatteredFeaturePiece::generateAirBox(World* world, StructureBoundingBox& chunkBB, int x0, int y0, int z0, int x1, int y1, int z1)
{
    fillWithBlocks(world, chunkBB, x0, y0, z0, x1, y1, z1, 0, 0, false);
}

void ScatteredFeaturePiece::fillColumnDown(World* world, int blockId, int metadata, int x, int startY, int z, StructureBoundingBox& chunkBB)
{
    fillCurrentPositionBlocksDownwards(world, blockId, metadata, x, startY, z, chunkBB);
}

bool ScatteredFeaturePiece::createChest(World* world, StructureBoundingBox& chunkBB, RevisionEngine::util::Random& random, int x, int y, int z, std::vector<StructurePieceTreasure*>& treasure, int count)
{
    int worldX = getXWithOffset(x, z);
    int worldY = getYWithOffset(y);
    int worldZ = getZWithOffset(x, z);
    if (!chunkBB.isVecInside(worldX, worldY, worldZ) || world->getBlockId(worldX, worldY, worldZ) == Block::chest->blockID)
    {
        return false;
    }
    createTreasureChestAtCurrentPosition(world, chunkBB, random, x, y, z, treasure, count);
    return true;
}

int ScatteredFeaturePiece::getOrientationData(int blockId, int metadata)
{
    return getMetadataWithOffset(blockId, metadata);
}

std::vector<StructurePieceTreasure*>& DesertPyramidPiece::treasureItems()
{
    static std::vector<StructurePieceTreasure*> items = {new StructurePieceTreasure(Item::diamond->shiftedIndex, 0, 1, 3, 3), new StructurePieceTreasure(Item::ingotIron->shiftedIndex, 0, 1, 5, 10), new StructurePieceTreasure(Item::ingotGold->shiftedIndex, 0, 2, 7, 15), new StructurePieceTreasure(Item::bone->shiftedIndex, 0, 4, 6, 20), new StructurePieceTreasure(Item::rottenFlesh->shiftedIndex, 0, 3, 7, 16)
    };
    return items;
}

DesertPyramidPiece::DesertPyramidPiece(RevisionEngine::util::Random& random, int west, int north) : ScatteredFeaturePiece(random, west, 64, north, 21, 15, 21)
{
    hasPlacedChest[0] = false;
    hasPlacedChest[1] = false;
    hasPlacedChest[2] = false;
    hasPlacedChest[3] = false;
}

bool DesertPyramidPiece::addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox)
{
    // pyramid
    generateBox(world, structureboundingbox, 0, -4, 0, width - 1, 0, depth - 1, Block::sandStone->blockID, Block::sandStone->blockID, false);
    for (int pos = 1; pos <= 9; pos++)
    {
        generateBox(world, structureboundingbox, pos, pos, pos, width - 1 - pos, pos, depth - 1 - pos, Block::sandStone->blockID, Block::sandStone->blockID, false);
        generateBox(world, structureboundingbox, pos + 1, pos, pos + 1, width - 2 - pos, pos, depth - 2 - pos, 0, 0, false);
    }
    for (int x = 0; x < width; x++)
    {
        for (int z = 0; z < depth; z++)
        {
            fillColumnDown(world, Block::sandStone->blockID, 0, x, -5, z, structureboundingbox);
        }
    }

    int stairsNorth = getOrientationData(Block::stairsSandStone->blockID, 3);
    int stairsSouth = getOrientationData(Block::stairsSandStone->blockID, 2);
    int stairsEast = getOrientationData(Block::stairsSandStone->blockID, 0);
    int stairsWest = getOrientationData(Block::stairsSandStone->blockID, 1);
    const int baseDecoColor = 1;
    const int blue = 11;

    // towers
    generateBox(world, structureboundingbox, 0, 0, 0, 4, 9, 4, Block::sandStone->blockID, 0, false);
    generateBox(world, structureboundingbox, 1, 10, 1, 3, 10, 3, Block::sandStone->blockID, Block::sandStone->blockID, false);
    placeBlock(world, Block::stairsSandStone->blockID, stairsNorth, 2, 10, 0, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, stairsSouth, 2, 10, 4, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, stairsEast, 0, 10, 2, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, stairsWest, 4, 10, 2, structureboundingbox);
    generateBox(world, structureboundingbox, width - 5, 0, 0, width - 1, 9, 4, Block::sandStone->blockID, 0, false);
    generateBox(world, structureboundingbox, width - 4, 10, 1, width - 2, 10, 3, Block::sandStone->blockID, Block::sandStone->blockID, false);
    placeBlock(world, Block::stairsSandStone->blockID, stairsNorth, width - 3, 10, 0, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, stairsSouth, width - 3, 10, 4, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, stairsEast, width - 5, 10, 2, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, stairsWest, width - 1, 10, 2, structureboundingbox);

    // entrance
    generateBox(world, structureboundingbox, 8, 0, 0, 12, 4, 4, Block::sandStone->blockID, 0, false);
    generateBox(world, structureboundingbox, 9, 1, 0, 11, 3, 4, 0, 0, false);
    placeBlock(world, Block::sandStone->blockID, 2, 9, 1, 1, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 2, 9, 2, 1, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 2, 9, 3, 1, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 2, 10, 3, 1, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 2, 11, 3, 1, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 2, 11, 2, 1, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 2, 11, 1, 1, structureboundingbox);

    // tower pathways
    generateBox(world, structureboundingbox, 4, 1, 1, 8, 3, 3, Block::sandStone->blockID, 0, false);
    generateBox(world, structureboundingbox, 4, 1, 2, 8, 2, 2, 0, 0, false);
    generateBox(world, structureboundingbox, 12, 1, 1, 16, 3, 3, Block::sandStone->blockID, 0, false);
    generateBox(world, structureboundingbox, 12, 1, 2, 16, 2, 2, 0, 0, false);

    // hall floor and pillars
    generateBox(world, structureboundingbox, 5, 4, 5, width - 6, 4, depth - 6, Block::sandStone->blockID, Block::sandStone->blockID, false);
    generateBox(world, structureboundingbox, 9, 4, 9, 11, 4, 11, 0, 0, false);
    generateBox(world, structureboundingbox, 8, 1, 8, 8, 3, 8, Block::sandStone->blockID, 2, Block::sandStone->blockID, 2, false);
    generateBox(world, structureboundingbox, 12, 1, 8, 12, 3, 8, Block::sandStone->blockID, 2, Block::sandStone->blockID, 2, false);
    generateBox(world, structureboundingbox, 8, 1, 12, 8, 3, 12, Block::sandStone->blockID, 2, Block::sandStone->blockID, 2, false);
    generateBox(world, structureboundingbox, 12, 1, 12, 12, 3, 12, Block::sandStone->blockID, 2, Block::sandStone->blockID, 2, false);

    // catwalks
    generateBox(world, structureboundingbox, 1, 1, 5, 4, 4, 11, Block::sandStone->blockID, Block::sandStone->blockID, false);
    generateBox(world, structureboundingbox, width - 5, 1, 5, width - 2, 4, 11, Block::sandStone->blockID, Block::sandStone->blockID, false);
    generateBox(world, structureboundingbox, 6, 7, 9, 6, 7, 11, Block::sandStone->blockID, Block::sandStone->blockID, false);
    generateBox(world, structureboundingbox, width - 7, 7, 9, width - 7, 7, 11, Block::sandStone->blockID, Block::sandStone->blockID, false);
    generateBox(world, structureboundingbox, 5, 5, 9, 5, 7, 11, Block::sandStone->blockID, 2, Block::sandStone->blockID, 2, false);
    generateBox(world, structureboundingbox, width - 6, 5, 9, width - 6, 7, 11, Block::sandStone->blockID, 2, Block::sandStone->blockID, 2, false);
    placeBlock(world, 0, 0, 5, 5, 10, structureboundingbox);
    placeBlock(world, 0, 0, 5, 6, 10, structureboundingbox);
    placeBlock(world, 0, 0, 6, 6, 10, structureboundingbox);
    placeBlock(world, 0, 0, width - 6, 5, 10, structureboundingbox);
    placeBlock(world, 0, 0, width - 6, 6, 10, structureboundingbox);
    placeBlock(world, 0, 0, width - 7, 6, 10, structureboundingbox);

    // tower stairs
    generateBox(world, structureboundingbox, 2, 4, 4, 2, 6, 4, 0, 0, false);
    generateBox(world, structureboundingbox, width - 3, 4, 4, width - 3, 6, 4, 0, 0, false);
    placeBlock(world, Block::stairsSandStone->blockID, stairsNorth, 2, 4, 5, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, stairsNorth, 2, 3, 4, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, stairsNorth, width - 3, 4, 5, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, stairsNorth, width - 3, 3, 4, structureboundingbox);
    generateBox(world, structureboundingbox, 1, 1, 3, 2, 2, 3, Block::sandStone->blockID, Block::sandStone->blockID, false);
    generateBox(world, structureboundingbox, width - 3, 1, 3, width - 2, 2, 3, Block::sandStone->blockID, Block::sandStone->blockID, false);
    placeBlock(world, Block::stairsSandStone->blockID, 0, 1, 1, 2, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, 0, width - 2, 1, 2, structureboundingbox);
    placeBlock(world, Block::stairSingle->blockID, 1, 1, 2, 2, structureboundingbox);
    placeBlock(world, Block::stairSingle->blockID, 1, width - 2, 2, 2, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, stairsWest, 2, 1, 2, structureboundingbox);
    placeBlock(world, Block::stairsSandStone->blockID, stairsEast, width - 3, 1, 2, structureboundingbox);

    // indoor decoration
    generateBox(world, structureboundingbox, 4, 3, 5, 4, 3, 18, Block::sandStone->blockID, Block::sandStone->blockID, false);
    generateBox(world, structureboundingbox, width - 5, 3, 5, width - 5, 3, 17, Block::sandStone->blockID, Block::sandStone->blockID, false);
    generateBox(world, structureboundingbox, 3, 1, 5, 4, 2, 16, 0, 0, false);
    generateBox(world, structureboundingbox, width - 6, 1, 5, width - 5, 2, 16, 0, 0, false);
    for (int z = 5; z <= 17; z += 2)
    {
        placeBlock(world, Block::sandStone->blockID, 2, 4, 1, z, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 1, 4, 2, z, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, width - 5, 1, z, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 1, width - 5, 2, z, structureboundingbox);
    }
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 10, 0, 7, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 10, 0, 8, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 9, 0, 9, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 11, 0, 9, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 8, 0, 10, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 12, 0, 10, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 7, 0, 10, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 13, 0, 10, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 9, 0, 11, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 11, 0, 11, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 10, 0, 12, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 10, 0, 13, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, blue, 10, 0, 10, structureboundingbox);

    // outdoor decoration
    for (int x = 0; x <= width - 1; x += width - 1)
    {
        placeBlock(world, Block::sandStone->blockID, 2, x, 2, 1, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 2, 2, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x, 2, 3, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x, 3, 1, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 3, 2, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x, 3, 3, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 4, 1, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 1, x, 4, 2, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 4, 3, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x, 5, 1, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 5, 2, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x, 5, 3, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 6, 1, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 1, x, 6, 2, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 6, 3, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 7, 1, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 7, 2, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 7, 3, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x, 8, 1, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x, 8, 2, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x, 8, 3, structureboundingbox);
    }
    for (int x = 2; x <= width - 3; x += width - 3 - 2)
    {
        placeBlock(world, Block::sandStone->blockID, 2, x - 1, 2, 0, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 2, 0, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x + 1, 2, 0, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x - 1, 3, 0, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 3, 0, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x + 1, 3, 0, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x - 1, 4, 0, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 1, x, 4, 0, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x + 1, 4, 0, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x - 1, 5, 0, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 5, 0, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x + 1, 5, 0, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x - 1, 6, 0, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 1, x, 6, 0, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x + 1, 6, 0, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x - 1, 7, 0, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x, 7, 0, structureboundingbox);
        placeBlock(world, Block::cloth->blockID, baseDecoColor, x + 1, 7, 0, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x - 1, 8, 0, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x, 8, 0, structureboundingbox);
        placeBlock(world, Block::sandStone->blockID, 2, x + 1, 8, 0, structureboundingbox);
    }
    generateBox(world, structureboundingbox, 8, 4, 0, 12, 6, 0, Block::sandStone->blockID, 2, Block::sandStone->blockID, 2, false);
    placeBlock(world, 0, 0, 8, 6, 0, structureboundingbox);
    placeBlock(world, 0, 0, 12, 6, 0, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 9, 5, 0, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 1, 10, 5, 0, structureboundingbox);
    placeBlock(world, Block::cloth->blockID, baseDecoColor, 11, 5, 0, structureboundingbox);

    // tombs
    generateBox(world, structureboundingbox, 8, -14, 8, 12, -11, 12, Block::sandStone->blockID, 2, Block::sandStone->blockID, 2, false);
    generateBox(world, structureboundingbox, 8, -10, 8, 12, -10, 12, Block::sandStone->blockID, 1, Block::sandStone->blockID, 1, false);
    generateBox(world, structureboundingbox, 8, -9, 8, 12, -9, 12, Block::sandStone->blockID, 2, Block::sandStone->blockID, 2, false);
    generateBox(world, structureboundingbox, 8, -8, 8, 12, -1, 12, Block::sandStone->blockID, Block::sandStone->blockID, false);
    generateBox(world, structureboundingbox, 9, -11, 9, 11, -1, 11, 0, 0, false);
    placeBlock(world, Block::pressurePlateStone->blockID, 0, 10, -11, 10, structureboundingbox);
    generateBox(world, structureboundingbox, 9, -13, 9, 11, -13, 11, Block::tnt->blockID, 0, false);
    placeBlock(world, 0, 0, 8, -11, 10, structureboundingbox);
    placeBlock(world, 0, 0, 8, -10, 10, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 1, 7, -10, 10, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 2, 7, -11, 10, structureboundingbox);
    placeBlock(world, 0, 0, 12, -11, 10, structureboundingbox);
    placeBlock(world, 0, 0, 12, -10, 10, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 1, 13, -10, 10, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 2, 13, -11, 10, structureboundingbox);
    placeBlock(world, 0, 0, 10, -11, 8, structureboundingbox);
    placeBlock(world, 0, 0, 10, -10, 8, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 1, 10, -10, 7, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 2, 10, -11, 7, structureboundingbox);
    placeBlock(world, 0, 0, 10, -11, 12, structureboundingbox);
    placeBlock(world, 0, 0, 10, -10, 12, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 1, 10, -10, 13, structureboundingbox);
    placeBlock(world, Block::sandStone->blockID, 2, 10, -11, 13, structureboundingbox);

    // chests
    static const int chestX[4] = {1, 0, -1, 0};
    static const int chestZ[4] = {0, 1, 0, -1};
    for (int i = 0; i < 4; i++)
    {
        if (!hasPlacedChest[i])
        {
            hasPlacedChest[i] = createChest(world, structureboundingbox, random, 10 + chestX[i] * 2, -11, 10 + chestZ[i] * 2, treasureItems(), 2 + random.nextInt(5));
        }
    }

    return true;
}

} // namespace RevisionEngine