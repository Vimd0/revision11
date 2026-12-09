#pragma once

namespace RevisionEngine
{

// Weighted village piece with an instance limit.
class StructureVillagePieceWeight
{
public:
    const void* villagePieceClass;
    const int villagePieceWeight;
    int villagePiecesSpawned;
    int villagePiecesLimit;

    StructureVillagePieceWeight(const void* class1, int i, int j) : villagePieceClass(class1), villagePieceWeight(i), villagePiecesSpawned(0), villagePiecesLimit(j)
    {
    }

    bool canSpawnMoreVillagePiecesOfType(int i) const
    {
        (void)i;
        return villagePiecesLimit == 0 || villagePiecesSpawned < villagePiecesLimit;
    }

    bool canSpawnMoreVillagePieces() const
    {
        return villagePiecesLimit == 0 || villagePiecesSpawned < villagePiecesLimit;
    }
};

} // namespace RevisionEngine
