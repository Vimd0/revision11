#pragma once

#include <string>

namespace RevisionEngine::util
{

class Random;

class MathHelper
{
public:
    static float sin(float f);
    static float cos(float f);
    static float sqrt_float(float f);
    static float sqrt_double(double d);
    static double atan2(double y, double x);
    static int floor_float(float f);
    static int ceiling_float_int(float f);
    static int func_40346_b(double d);
    static int floor_double(double d);
    static long floor_double_long(double d);
    static float abs(float f);
    static int abs(int i);
    static int clamp_int(int i, int j, int k);
    static double abs_max(double d, double d1);
    static int bucketInt(int i, int j);
    static float wrapAngleTo180_float(float value);
    static float stepToward(float current, float target);
    static bool stringNullOrLengthZero(const char* s);
    static int getRandomIntegerInRange(Random& random, int i, int j);
};

} // namespace RevisionEngine::util
