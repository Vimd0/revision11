#pragma once

#include "world/BiomeDecorator.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class World;
class BiomeGenBase;
class WorldGenSpikes;

class BiomeEndDecorator : public BiomeDecorator
{
public:
    explicit BiomeEndDecorator(BiomeGenBase* biomegenbase);

protected:
    void decorate() override;

    WorldGenSpikes* spikeGen;
};

} // namespace RevisionEngine

