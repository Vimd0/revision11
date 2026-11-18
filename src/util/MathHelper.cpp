#include "util/MathHelper.h"

#include "util/Random.h"

#include <array>
#include <cmath>
using RevisionEngine::util::MathHelper;

namespace RevisionEngine::util
{

namespace
{

const std::array<float, 0x10000> SIN_TABLE = []
{
    std::array<float, 0x10000> table{};
    for (int i = 0; i < 0x10000; i++)
    {
        table[static_cast<std::size_t>(i)] = static_cast<float>(std::sin((static_cast<double>(i) * 3.1415926535897931 * 2.0) / 65536.0));
    }
    return table;
}

();

} // namespace

float MathHelper::sin(float f)
{
    return SIN_TABLE[static_cast<std::size_t>(static_cast<int>(f * 10430.38f)) & 0xffff];
}

float MathHelper::cos(float f)
{
    return SIN_TABLE[static_cast<std::size_t>(static_cast<int>(f * 10430.38f + 16384.0f)) & 0xffff];
}

float MathHelper::sqrt_float(float f)
{
    return static_cast<float>(std::sqrt(f));
}

float MathHelper::sqrt_double(double d)
{
    return static_cast<float>(std::sqrt(d));
}

double MathHelper::atan2(double y, double x)
{
    return std::atan2(y, x);
}

int MathHelper::floor_float(float f)
{
    const int i = static_cast<int>(f);
    return f >= static_cast<float>(i) ? i : i - 1;
}

int MathHelper::ceiling_float_int(float f)
{
    const int i = static_cast<int>(f);
    return f > static_cast<float>(i) ? i + 1 : i;
}

int MathHelper::func_40346_b(double d)
{
    return static_cast<int>(d + 1024.0) - 1024;
}

int MathHelper::floor_double(double d)
{
    const int i = static_cast<int>(d);
    return d >= static_cast<double>(i) ? i : i - 1;
}

long MathHelper::floor_double_long(double d)
{
    const long l = static_cast<long>(d);
    return d >= static_cast<double>(l) ? l : l - 1L;
}

float MathHelper::abs(float f)
{
    return f < 0.0f ? -f : f;
}

int MathHelper::abs(int i)
{
    return i < 0 ? -i : i;
}

int MathHelper::clamp_int(int i, int j, int k)
{
    if (i < j)
    {
        return j;
    }
    if (i > k)
    {
        return k;
    }
    return i;
}

double MathHelper::abs_max(double d, double d1)
{
    if (d < 0.0)
    {
        d = -d;
    }
    if (d1 < 0.0)
    {
        d1 = -d1;
    }
    return d <= d1 ? d1 : d;
}

int MathHelper::bucketInt(int i, int j)
{
    if (i < 0)
    {
        return -((-i - 1) / j) - 1;
    }
    return i / j;
}

float MathHelper::wrapAngleTo180_float(float value)
{
    value = std::fmod(value + 180.0f, 360.0f);
    if (value < 0.0f)
    {
        value += 360.0f;
    }
    return value - 180.0f;
}

float MathHelper::stepToward(float current, float target)
{
    if (target < current)
    {
        const float next = current - 0.04f;
        if (next > 1.0f) return 1.0f;
        if (next > target) return next;
        return target;
    }
    if (target > current)
    {
        const float next = current + 0.02f;
        if (next <= target && next > 0.0f) return next;
        return target;
    }
    return current;
}

bool MathHelper::stringNullOrLengthZero(const char* s)
{
    return s == nullptr || s[0] == '\0';
}

int MathHelper::getRandomIntegerInRange(Random& random, int i, int j)
{
    if (i >= j)
    {
        return i;
    }
    return random.nextInt((j - i) + 1) + i;
}

} // namespace RevisionEngine::util
