#include "world/level/ColorizerFoliage.h"

namespace RevisionEngine::util
{

std::array<int, 0x10000> ColorizerFoliage::foliageBuffer{};

void ColorizerFoliage::getFoilageBiomeColorizer(const std::vector<int>& buffer)
{
    for (std::size_t i = 0; i < foliageBuffer.size(); i++)
    {
        foliageBuffer[i] = buffer[i];
    }
}

int ColorizerFoliage::getFoliageColor(double temperature, double humidity)
{
    humidity *= temperature;
    const int i = static_cast<int>((1.0 - temperature) * 255.0);
    const int j = static_cast<int>((1.0 - humidity) * 255.0);
    return foliageBuffer[static_cast<std::size_t>(j << 8 | i) & 0xffff];
}

int ColorizerFoliage::getFoliageColorPine()
{
    return 0x619961;
}

int ColorizerFoliage::getFoliageColorBirch()
{
    return 0x80a755;
}

int ColorizerFoliage::getFoliageColorBasic()
{
    return 0x48b518;
}

} // namespace RevisionEngine::util
