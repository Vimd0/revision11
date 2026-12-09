#pragma once

#include "platform/GLTypes.h"

namespace RevisionEngine
{

// Collects the render passes of one world section and sorts them by distance.
class RenderList
{
public:
    RenderList();

    void func_861_a(int i, int j, int k, double d, double d1, double d2);
    bool func_862_a(int i, int j, int k);
    void func_858_a(int i);
    void func_860_a();
    void func_859_b();

private:
    int field_1242_a;
    int field_1241_b;
    int field_1240_c;
    double field_1239_d;
    double field_1238_e;
    double field_1237_f;
    RevisionEngine::platform::GLIntBuffer field_1236_g;
    bool field_1235_h;
    bool field_1234_i;
};

} // namespace RevisionEngine
