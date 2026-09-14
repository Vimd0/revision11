#include "util/Random.h"

#include <chrono>
#include <cmath>
#include <stdexcept>

namespace RevisionEngine::util
{

namespace
{

std::int64_t seedFromTime()
{
    const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
    return now ^ 0x5DEECE66DLL;
}

} // namespace

Random::Random() : seed(seedFromTime()), nextNextGaussian(0.0), haveNextNextGaussian(false)
{
}

Random::Random(std::int64_t seed) : seed(0), nextNextGaussian(0.0), haveNextNextGaussian(false)
{
    setSeed(seed);
}

void Random::setSeed(std::int64_t newSeed)
{
    seed = (static_cast<std::int64_t>(newSeed) ^ multiplier) & mask;
    haveNextNextGaussian = false;
}

int Random::next(int bits)
{
    seed = (seed * multiplier + addend) & mask;
    return static_cast<int>(static_cast<std::uint64_t>(seed) >> (48 - bits));
}

bool Random::nextBoolean()
{
    return next(1) != 0;
}

int Random::nextInt()
{
    return next(32);
}

int Random::nextInt(int bound)
{
    if (bound <= 0)
    {
        throw std::invalid_argument("bound must be positive");
    }
    int r = next(31);
    const int m = bound - 1;
    if ((bound & m) == 0)
    {
        r = static_cast<int>((static_cast<std::int64_t>(bound) * r) >> 31);
    }
    else
    {
        int u = r;
        for (;;)
        {
            r = u % bound;
            if (u - r + m >= 0)
            {
                break;
            }
            u = next(31);
        }
    }
    return r;
}

std::int64_t Random::nextLong()
{
    return (static_cast<std::int64_t>(next(32)) << 32) + next(32);
}

float Random::nextFloat()
{
    return static_cast<float>(next(24)) / static_cast<float>(1 << 24);
}

double Random::nextDouble()
{
    return ((static_cast<std::int64_t>(next(26)) << 27) + next(27)) * (1.0 / 9007199254740992.0);
}

double Random::nextGaussian()
{
    if (haveNextNextGaussian)
    {
        haveNextNextGaussian = false;
        return nextNextGaussian;
    }
    double v1;
    double v2;
    double s;
    do
    {
        v1 = 2.0 * nextDouble() - 1.0;
        v2 = 2.0 * nextDouble() - 1.0;
        s = v1 * v1 + v2 * v2;
    } while (s >= 1.0 || s == 0.0);
    const double scaling = std::sqrt(-2.0 * std::log(s) / s);
    nextNextGaussian = v2 * scaling;
    haveNextNextGaussian = true;
    return v1 * scaling;
}

Random& mathRandom()
{
    static Random random;
    return random;
}

} // namespace RevisionEngine::util
