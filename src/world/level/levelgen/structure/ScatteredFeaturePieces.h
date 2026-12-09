#pragma once

#include "world/level/levelgen/structure/StructureComponent.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class StructurePieceTreasure;
class World;

class ScatteredFeaturePiece : public StructureComponent
{
protected:
    ScatteredFeaturePiece(RevisionEngine::util::Random& random, int west, int floor, int north, int width, int height, int depth);

    bool updateAverageGroundHeight(World* world, StructureBoundingBox& chunkBB, int offset);
    void placeBlock(World* world, int blockId, int metadata, int x, int y, int z, StructureBoundingBox& chunkBB);
    void generateBox(World* world, StructureBoundingBox& chunkBB, int x0, int y0, int z0, int x1, int y1, int z1, int edgeId, int fillId, bool skipAir);
    void generateBox(World* world, StructureBoundingBox& chunkBB, int x0, int y0, int z0, int x1, int y1, int z1, int edgeId, int edgeMetadata, int fillId, int fillMetadata, bool skipAir);
    void generateAirBox(World* world, StructureBoundingBox& chunkBB, int x0, int y0, int z0, int x1, int y1, int z1);
    void fillColumnDown(World* world, int blockId, int metadata, int x, int startY, int z, StructureBoundingBox& chunkBB);
    bool createChest(World* world, StructureBoundingBox& chunkBB, RevisionEngine::util::Random& random, int x, int y, int z, std::vector<StructurePieceTreasure*>& treasure, int count);
    int getOrientationData(int blockId, int metadata);

protected:
    int width;
    int height;
    int depth;
    int heightPosition;
};

class DesertPyramidPiece : public ScatteredFeaturePiece
{
public:
    DesertPyramidPiece(RevisionEngine::util::Random& random, int west, int north);
    bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) override;

private:
    bool hasPlacedChest[4];
    static std::vector<StructurePieceTreasure*>& treasureItems();
};

} // namespace RevisionEngine