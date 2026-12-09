#pragma once

#include <array>
#include <vector>

namespace RevisionEngine::util
{

// Tints foliage by temperature and humidity.
class ColorizerFoliage
{
public:
    static void getFoilageBiomeColorizer(const std::vector<int>& buffer);
    static int getFoliageColor(double temperature, double humidity);
    static int getFoliageColorPine();
    static int getFoliageColorBirch();
    static int getFoliageColorBasic();

private:
    static std::array<int, 0x10000> foliageBuffer;
};

} // namespace RevisionEngine::util
