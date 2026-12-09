#include "world/level/levelgen/NoiseGeneratorOctaves.h"

#include "world/level/levelgen/NoiseGeneratorPerlin.h"
#include "util/MathHelper.h"
#include "util/Random.h"

#include <cstddef>

namespace RevisionEngine
{

NoiseGeneratorOctaves::NoiseGeneratorOctaves(RevisionEngine::util::Random& random, int i) : octaves(i)
{
    generatorCollection.reserve(static_cast<std::size_t>(i));
    for (int j = 0; j < i; j++)
    {
        generatorCollection.push_back(std::make_unique<NoiseGeneratorPerlin>(random));
    }
}

double* NoiseGeneratorOctaves::generateNoiseOctaves(double ad[], double i, double j, double k, int l, int i1, int j1, double d, double d1, double d2)
{
    const std::size_t len = static_cast<std::size_t>(l) * static_cast<std::size_t>(i1) * static_cast<std::size_t>(j1);
    if (ad == nullptr)
    {
        ad = new double[len];
    }
    for (std::size_t k1 = 0; k1 < len; k1++)
    {
        ad[k1] = 0.0;
    }
    double d3 = 1.0;
    for (int l1 = 0; l1 < octaves; l1++)
    {
        double d4 = i * d3 * d;
        double d5 = j * d3 * d1;
        double d6 = k * d3 * d2;
        long l2 = RevisionEngine::util::MathHelper::floor_double_long(d4);
        long l3 = RevisionEngine::util::MathHelper::floor_double_long(d6);
        d4 -= static_cast<double>(l2);
        d6 -= static_cast<double>(l3);
        l2 %= 0x1000000L;
        l3 %= 0x1000000L;
        d4 += static_cast<double>(l2);
        d6 += static_cast<double>(l3);
        generatorCollection[static_cast<std::size_t>(l1)]->func_805_a(ad, d4, d5, d6, l, i1, j1, d * d3, d1 * d3, d2 * d3, d3);
        d3 /= 2.0;
    }
    return ad;
}

double* NoiseGeneratorOctaves::func_4109_a(double ad[], int i, int j, int k, int l, double d, double d1, double d2)
{
    (void)d2;
    return generateNoiseOctaves(ad, i, 10, j, k, 1, l, d, 1.0, d1);
}

double NoiseGeneratorOctaves::func_806_a(double d, double d1)
{
    double value = 0.0;
    double frequency = 1.0;
    for (int i = 0; i < octaves; i++)
    {
        value += generatorCollection[static_cast<std::size_t>(i)]->func_801_a(d * frequency, d1 * frequency) / frequency;
        frequency /= 2.0;
    }
    return value;
}

} // namespace RevisionEngine
