#pragma once

#include "world/NoiseGenerator.h"

#include <memory>
#include <vector>

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class NoiseGeneratorPerlin;

class NoiseGeneratorOctaves : public NoiseGenerator
{
public:
    NoiseGeneratorOctaves(RevisionEngine::util::Random& random, int i);

    double* generateNoiseOctaves(double ad[], int i, int j, int k, int l, int i1, int j1, double d, double d1, double d2);
    double* func_4109_a(double ad[], int i, int j, int k, int l, double d, double d1, double d2);

private:
    std::vector<std::unique_ptr<NoiseGeneratorPerlin>> generatorCollection;
    int octaves;
};

} // namespace RevisionEngine
