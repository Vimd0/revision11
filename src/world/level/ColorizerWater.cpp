#include "world/level/ColorizerWater.h"

namespace RevisionEngine::util
{

std::array<int, 0x10000> ColorizerWater::waterBuffer{};

void ColorizerWater::setWaterBiomeColorizer(const std::vector<int>& buffer)
{
    for (std::size_t i = 0; i < waterBuffer.size(); i++)
    {
        waterBuffer[i] = buffer[i];
    }
}

} // namespace RevisionEngine::util
