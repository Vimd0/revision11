#pragma once

#include <cstdint>

namespace RevisionEngine::util
{

// Java-compatible 48-bit linear congruential random generator.
class Random
{
public:
    Random();
    explicit Random(std::int64_t seed);

    void setSeed(std::int64_t seed);

    bool nextBoolean();
    int nextInt();
    int nextInt(int bound);
    std::int64_t nextLong();
    float nextFloat();
    double nextDouble();
    double nextGaussian();

    static constexpr std::int64_t multiplier = 0x5DEECE66DLL;
    static constexpr std::int64_t addend = 0xBLL;
    static constexpr std::int64_t mask = (1LL << 48) - 1;

private:
    int next(int bits);

    std::int64_t seed;
    double nextNextGaussian;
    bool haveNextNextGaussian;
};

Random& mathRandom();

} // namespace RevisionEngine::util
