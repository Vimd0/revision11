#pragma once

#include "util/Random.h"

#include <cstdint>

namespace RevisionEngine
{

class IChunkProvider;
class World;

// Base class for cave and ravine carvers.
class MapGenBase
{
public:
    MapGenBase();
    virtual ~MapGenBase();

    virtual void generate(IChunkProvider* ichunkprovider, World* world, int i, int j, std::uint8_t* abyte0);

protected:
    int range;
    RevisionEngine::util::Random rand;
    World* worldObj;

    virtual void recursiveGenerate(World* world, int i, int j, int k, int l, std::uint8_t* abyte0);
};

} // namespace RevisionEngine

