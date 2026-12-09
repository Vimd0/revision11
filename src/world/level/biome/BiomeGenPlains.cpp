#include "world/level/biome/BiomeGenPlains.h"

#include "world/level/biome/BiomeDecorator.h"

namespace RevisionEngine
{

BiomeGenPlains::BiomeGenPlains(int i) : BiomeGenBase(i)
{
    biomeDecorator->treesPerChunk = -999;
    biomeDecorator->flowersPerChunk = 4;
    biomeDecorator->grassPerChunk = 10;
}

} // namespace RevisionEngine
