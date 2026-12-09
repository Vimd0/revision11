#include "world/level/levelgen/NoiseGeneratorPerlin.h"

#include "util/Random.h"

namespace RevisionEngine
{

NoiseGeneratorPerlin::NoiseGeneratorPerlin() : xCoord(0.0), yCoord(0.0), zCoord(0.0), permutations{}
{
    RevisionEngine::util::Random random;
    initializePermutations(random);
}

NoiseGeneratorPerlin::NoiseGeneratorPerlin(RevisionEngine::util::Random& random) : xCoord(0.0), yCoord(0.0), zCoord(0.0), permutations{}
{
    initializePermutations(random);
}

void NoiseGeneratorPerlin::initializePermutations(RevisionEngine::util::Random& random)
{
    xCoord = random.nextDouble() * 256.0;
    yCoord = random.nextDouble() * 256.0;
    zCoord = random.nextDouble() * 256.0;
    for (int i = 0; i < 256; i++)
    {
        permutations[static_cast<std::size_t>(i)] = i;
    }
    for (int j = 0; j < 256; j++)
    {
        const int k = random.nextInt(256 - j) + j;
        const int l = permutations[static_cast<std::size_t>(j)];
        permutations[static_cast<std::size_t>(j)] = permutations[static_cast<std::size_t>(k)];
        permutations[static_cast<std::size_t>(k)] = l;
        permutations[static_cast<std::size_t>(j + 256)] = permutations[static_cast<std::size_t>(j)];
    }
}

double NoiseGeneratorPerlin::lerp(double d, double d1, double d2)
{
    return d1 + d * (d2 - d1);
}

double NoiseGeneratorPerlin::generateNoise(double d, double d1, double d2)
{
    const double x = d + xCoord;
    const double y = d1 + yCoord;
    const double z = d2 + zCoord;
    int xi = static_cast<int>(x);
    int yi = static_cast<int>(y);
    int zi = static_cast<int>(z);
    if (x < xi) xi--;
    if (y < yi) yi--;
    if (z < zi) zi--;
    const int X = xi & 255;
    const int Y = yi & 255;
    const int Z = zi & 255;
    const double fx = x - xi;
    const double fy = y - yi;
    const double fz = z - zi;
    const double u = fx * fx * fx * (fx * (fx * 6.0 - 15.0) + 10.0);
    const double v = fy * fy * fy * (fy * (fy * 6.0 - 15.0) + 10.0);
    const double w = fz * fz * fz * (fz * (fz * 6.0 - 15.0) + 10.0);
    const int A = permutations[static_cast<std::size_t>(X)] + Y;
    const int AA = permutations[static_cast<std::size_t>(A)] + Z;
    const int AB = permutations[static_cast<std::size_t>(A + 1)] + Z;
    const int B = permutations[static_cast<std::size_t>(X + 1)] + Y;
    const int BA = permutations[static_cast<std::size_t>(B)] + Z;
    const int BB = permutations[static_cast<std::size_t>(B + 1)] + Z;
    return lerp(w, lerp(v, lerp(u, grad(permutations[static_cast<std::size_t>(AA)], fx, fy, fz), grad(permutations[static_cast<std::size_t>(BA)], fx - 1.0, fy, fz)), lerp(u, grad(permutations[static_cast<std::size_t>(AB)], fx, fy - 1.0, fz), grad(permutations[static_cast<std::size_t>(BB)], fx - 1.0, fy - 1.0, fz))), lerp(v, lerp(u, grad(permutations[static_cast<std::size_t>(AA + 1)], fx, fy, fz - 1.0), grad(permutations[static_cast<std::size_t>(BA + 1)], fx - 1.0, fy, fz - 1.0)), lerp(u, grad(permutations[static_cast<std::size_t>(AB + 1)], fx, fy - 1.0, fz - 1.0), grad(permutations[static_cast<std::size_t>(BB + 1)], fx - 1.0, fy - 1.0, fz - 1.0))));
}

double NoiseGeneratorPerlin::func_801_a(double d, double d1)
{
    return generateNoise(d, d1, 0.0);
}

double NoiseGeneratorPerlin::func_4110_a(int i, double d, double d1)
{
    const int j = i & 0xf;
    const double d2 = static_cast<double>(1 - ((j & 8) >> 3)) * d;
    const double d3 = j >= 4 ? (j != 12 && j != 14 ? d1 : d) : 0.0;
    return ((j & 1) != 0 ? -d2 : d2) + ((j & 2) != 0 ? -d3 : d3);
}

double NoiseGeneratorPerlin::grad(int i, double d, double d1, double d2)
{
    const int j = i & 0xf;
    const double d3 = j >= 8 ? d1 : d;
    const double d4 = j >= 4 ? (j != 12 && j != 14 ? d2 : d) : d1;
    return ((j & 1) != 0 ? -d3 : d3) + ((j & 2) != 0 ? -d4 : d4);
}

void NoiseGeneratorPerlin::func_805_a(double ad[], double d, double d1, double d2, int i, int j, int k, double d3, double d4, double d5, double d6)
{
    if (j == 1)
    {
        const double d12 = 1.0 / d6;
        std::size_t out = 0;
        for (int i4 = 0; i4 < i; i4++)
        {
            double d14 = d + static_cast<double>(i4) * d3 + xCoord;
            int j4 = static_cast<int>(d14);
            if (d14 < static_cast<double>(j4))
            {
                j4--;
            }
            const int k4 = j4 & 0xff;
            d14 -= static_cast<double>(j4);
            const double d17 = d14 * d14 * d14 * (d14 * (d14 * 6.0 - 15.0) + 10.0);
            for (int l4 = 0; l4 < k; l4++)
            {
                double d19 = d2 + static_cast<double>(l4) * d5 + zCoord;
                int j5 = static_cast<int>(d19);
                if (d19 < static_cast<double>(j5))
                {
                    j5--;
                }
                const int l5 = j5 & 0xff;
                d19 -= static_cast<double>(j5);
                const double d21 = d19 * d19 * d19 * (d19 * (d19 * 6.0 - 15.0) + 10.0);
                const int p0 = permutations[static_cast<std::size_t>(k4)] + 0;
                const int p1 = permutations[static_cast<std::size_t>(p0)] + l5;
                const int p2 = permutations[static_cast<std::size_t>(k4 + 1)] + 0;
                const int p3 = permutations[static_cast<std::size_t>(p2)] + l5;
                const double d9 = lerp(d17, func_4110_a(permutations[static_cast<std::size_t>(p1)], d14, d19), grad(permutations[static_cast<std::size_t>(p3)], d14 - 1.0, 0.0, d19));
                const double d11 = lerp(d17, grad(permutations[static_cast<std::size_t>(p1 + 1)], d14, 0.0, d19 - 1.0), grad(permutations[static_cast<std::size_t>(p3 + 1)], d14 - 1.0, 0.0, d19 - 1.0));
                const double d23 = lerp(d21, d9, d11);
                ad[out++] += d23 * d12;
            }
        }
        return;
    }
    std::size_t out = 0;
    const double d7 = 1.0 / d6;
    int i2 = -1;
    double d13 = 0.0;
    double d15 = 0.0;
    double d16 = 0.0;
    double d18 = 0.0;
    for (int i5 = 0; i5 < i; i5++)
    {
        double d20 = d + static_cast<double>(i5) * d3 + xCoord;
        int k5 = static_cast<int>(d20);
        if (d20 < static_cast<double>(k5))
        {
            k5--;
        }
        const int i6 = k5 & 0xff;
        d20 -= static_cast<double>(k5);
        const double d22 = d20 * d20 * d20 * (d20 * (d20 * 6.0 - 15.0) + 10.0);
        for (int j6 = 0; j6 < k; j6++)
        {
            double d24 = d2 + static_cast<double>(j6) * d5 + zCoord;
            int k6 = static_cast<int>(d24);
            if (d24 < static_cast<double>(k6))
            {
                k6--;
            }
            const int l6 = k6 & 0xff;
            d24 -= static_cast<double>(k6);
            const double d25 = d24 * d24 * d24 * (d24 * (d24 * 6.0 - 15.0) + 10.0);
            for (int i7 = 0; i7 < j; i7++)
            {
                double d26 = d1 + static_cast<double>(i7) * d4 + yCoord;
                int j7 = static_cast<int>(d26);
                if (d26 < static_cast<double>(j7))
                {
                    j7--;
                }
                const int k7 = j7 & 0xff;
                d26 -= static_cast<double>(j7);
                const double d27 = d26 * d26 * d26 * (d26 * (d26 * 6.0 - 15.0) + 10.0);
                if (i7 == 0 || k7 != i2)
                {
                    i2 = k7;
                    const int j2 = permutations[static_cast<std::size_t>(i6)] + k7;
                    const int k2 = permutations[static_cast<std::size_t>(j2)] + l6;
                    const int l2 = permutations[static_cast<std::size_t>(j2 + 1)] + l6;
                    const int i3 = permutations[static_cast<std::size_t>(i6 + 1)] + k7;
                    const int k3 = permutations[static_cast<std::size_t>(i3)] + l6;
                    const int l3 = permutations[static_cast<std::size_t>(i3 + 1)] + l6;
                    d13 = lerp(d22, grad(permutations[static_cast<std::size_t>(k2)], d20, d26, d24), grad(permutations[static_cast<std::size_t>(k3)], d20 - 1.0, d26, d24));
                    d15 = lerp(d22, grad(permutations[static_cast<std::size_t>(l2)], d20, d26 - 1.0, d24), grad(permutations[static_cast<std::size_t>(l3)], d20 - 1.0, d26 - 1.0, d24));
                    d16 = lerp(d22, grad(permutations[static_cast<std::size_t>(k2 + 1)], d20, d26, d24 - 1.0), grad(permutations[static_cast<std::size_t>(k3 + 1)], d20 - 1.0, d26, d24 - 1.0));
                    d18 = lerp(d22, grad(permutations[static_cast<std::size_t>(l2 + 1)], d20, d26 - 1.0, d24 - 1.0), grad(permutations[static_cast<std::size_t>(l3 + 1)], d20 - 1.0, d26 - 1.0, d24 - 1.0));
                }
                const double d28 = lerp(d27, d13, d15);
                const double d29 = lerp(d27, d16, d18);
                const double d30 = lerp(d25, d28, d29);
                ad[out++] += d30 * d7;
            }
        }
    }
}

} // namespace RevisionEngine
