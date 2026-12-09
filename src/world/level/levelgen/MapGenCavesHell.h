#pragma once

#include "world/level/levelgen/MapGenBase.h"

namespace RevisionEngine
{

// Carves the cave systems of the Nether.
class MapGenCavesHell : public MapGenBase
{
public:
    MapGenCavesHell();

protected:
    void recursiveGenerate(World* world, int i, int j, int k, int l, std::uint8_t* abyte0) override;

private:
    void generateLargeCaveNode(int i, int j, std::uint8_t* abyte0, double d, double d1, double d2);
    void generateCaveNode(int i, int j, std::uint8_t* abyte0, double d, double d1, double d2, float f, float f1, float f2, int k, int l, double d3);
};

} // namespace RevisionEngine
