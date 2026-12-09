#pragma once

#include "world/level/levelgen/structure/StructureBoundingBox.h"

#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class ChunkPosition;
class StructurePieceBlockSelector;
class StructurePieceTreasure;
class TileEntityChest;
class World;

// Base class for one piece of a generated structure.
class StructureComponent
{
public:
    StructureComponent(int i);
    virtual ~StructureComponent();

    virtual void buildComponent(StructureComponent* structurecomponent, std::vector<StructureComponent*>& list, RevisionEngine::util::Random& random);
    virtual bool addComponentParts(World* world, RevisionEngine::util::Random& random, StructureBoundingBox structureboundingbox) = 0;

    StructureBoundingBox& getBoundingBox();
    const StructureBoundingBox& getBoundingBox() const;
    int getComponentType() const;

    static StructureComponent* getIntersectingStructureComponent(std::vector<StructureComponent*>& list, StructureBoundingBox structureboundingbox);
    virtual ChunkPosition func_40008_a_() const;

protected:
    StructureBoundingBox boundingBox;
    int coordBaseMode;
    int componentType;

    bool isLiquidInStructureBoundingBox(World* world, StructureBoundingBox structureboundingbox);
    int getXWithOffset(int i, int j);
    int getYWithOffset(int i);
    int getZWithOffset(int i, int j);
    int getMetadataWithOffset(int i, int j);
    void placeBlockAtCurrentPosition(World* world, int i, int j, int k, int l, int i1, StructureBoundingBox structureboundingbox);
    int getBlockIdAtCurrentPosition(World* world, int i, int j, int k, StructureBoundingBox structureboundingbox);
    void fillWithBlocks(World* world, StructureBoundingBox structureboundingbox, int i, int j, int k, int l, int i1, int j1, int k1, int l1, bool flag);
    void fillWithRandomizedBlocks(World* world, StructureBoundingBox structureboundingbox, int i, int j, int k, int l, int i1, int j1, bool flag, RevisionEngine::util::Random& random, StructurePieceBlockSelector* structurepieceblockselector);
    void randomlyFillWithBlocks(World* world, StructureBoundingBox structureboundingbox, RevisionEngine::util::Random& random, float f, int i, int j, int k, int l, int i1, int j1, int k1, int l1, bool flag);
    void randomlyPlaceBlock(World* world, StructureBoundingBox structureboundingbox, RevisionEngine::util::Random& random, float f, int i, int j, int k, int l, int i1);
    void randomlyRareFillWithBlocks(World* world, StructureBoundingBox structureboundingbox, int i, int j, int k, int l, int i1, int j1, int k1, bool flag);
    void clearCurrentPositionBlocksUpwards(World* world, int i, int j, int k, StructureBoundingBox structureboundingbox);
    void fillCurrentPositionBlocksDownwards(World* world, int i, int j, int k, int l, int i1, StructureBoundingBox structureboundingbox);
    void createTreasureChestAtCurrentPosition(World* world, StructureBoundingBox structureboundingbox, RevisionEngine::util::Random& random, int i, int j, int k, std::vector<StructurePieceTreasure*>& astructurepiecetreasure, int l);
    void placeDoorAtCurrentPosition(World* world, StructureBoundingBox structureboundingbox, RevisionEngine::util::Random& random, int i, int j, int k, int l);

private:
    static void fillTreasureChestWithLoot(RevisionEngine::util::Random& random, std::vector<StructurePieceTreasure*>& astructurepiecetreasure, TileEntityChest* tileentitychest, int i);
};

} // namespace RevisionEngine

