#pragma once

#include <array>
#include <vector>

namespace RevisionEngine::util
{

// Tints grass by temperature and humidity.
class ColorizerGrass
{
public:
    static void setGrassBiomeColorizer(const std::vector<int>& buffer);
    static int getGrassColor(double temperature, double humidity);

private:
    static std::array<int, 0x10000> grassBuffer;
};

} // namespace RevisionEngine::util
