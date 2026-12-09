#include "world/level/block/BlockWood.h"

#include "world/level/material/Material.h"

namespace RevisionEngine
{

constexpr int kWoodOak = 4;
constexpr int kWoodBirch = 214;
constexpr int kWoodSpruce = kWoodBirch - 16;

BlockWood::BlockWood(int i) : Block(i, kWoodOak, Material::wood)
{
}

int BlockWood::getBlockTextureFromSideAndMetadata(int, int j)
{
    switch (j & 3)
    {
    case 1:
        return kWoodSpruce;
    case 2:
        return kWoodBirch;
    default:
        return kWoodOak; // wood (oak)
    }
}

int BlockWood::damageDropped(int i)
{
    return i;
}

} // namespace RevisionEngine
