#pragma once

namespace RevisionEngine
{

// Piece weight with an instance limit for strongholds.
class StructureStrongholdPieceWeight
{
public:
    const void* pieceClass;
    const int pieceWeight;
    int instancesSpawned;
    int instancesLimit;

    StructureStrongholdPieceWeight(const void* class1, int i, int j) : pieceClass(class1), pieceWeight(i), instancesSpawned(0), instancesLimit(j)
    {
    }

    virtual ~StructureStrongholdPieceWeight()
    {
    }

    virtual bool canSpawnMoreStructuresOfType(int i) const
    {
        (void)i;
        return instancesLimit == 0 || instancesSpawned < instancesLimit;
    }

    virtual bool canSpawnMoreStructures() const
    {
        return instancesLimit == 0 || instancesSpawned < instancesLimit;
    }
};

} // namespace RevisionEngine
