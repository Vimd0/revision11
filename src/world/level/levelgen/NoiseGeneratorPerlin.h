#pragma once

#include "world/level/levelgen/NoiseGenerator.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

// Perlin noise with a seeded permutation table.
class NoiseGeneratorPerlin : public NoiseGenerator
{
public:
    NoiseGeneratorPerlin();
    explicit NoiseGeneratorPerlin(RevisionEngine::util::Random& random);

    double lerp(double d, double d1, double d2);
    double generateNoise(double d, double d1, double d2);
    double func_801_a(double d, double d1);
    double func_4110_a(int i, double d, double d1);
    double grad(int i, double d, double d1, double d2);
    void func_805_a(double ad[], double d, double d1, double d2, int i, int j, int k, double d3, double d4, double d5, double d6);

    double xCoord;
    double yCoord;
    double zCoord;

private:
    void initializePermutations(RevisionEngine::util::Random& random);

    std::array<int, 512> permutations;
};

} // namespace RevisionEngine
