#pragma once

#include <array>
#include <vector>

namespace RevisionEngine::util
{

class ColorizerWater
{
public:
    static void setWaterBiomeColorizer(const std::vector<int>& buffer);

private:
    static std::array<int, 0x10000> waterBuffer;
};

} // namespace RevisionEngine::util
