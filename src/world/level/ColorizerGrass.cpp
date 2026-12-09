#include "world/level/ColorizerGrass.h"

namespace RevisionEngine::util
{

std::array<int, 0x10000> ColorizerGrass::grassBuffer{};

void ColorizerGrass::setGrassBiomeColorizer(const std::vector<int>& buffer)
{
    for (std::size_t i = 0; i < grassBuffer.size(); i++)
    {
        grassBuffer[i] = buffer[i];
    }
}

int ColorizerGrass::getGrassColor(double temperature, double humidity)
{
    humidity *= temperature;
    const int i = static_cast<int>((1.0 - temperature) * 255.0);
    const int j = static_cast<int>((1.0 - humidity) * 255.0);
    return grassBuffer[static_cast<std::size_t>(j << 8 | i) & 0xffff];
}

} // namespace RevisionEngine::util
