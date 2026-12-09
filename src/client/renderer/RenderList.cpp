#include "client/renderer/RenderList.h"

#include "client/renderer/GLAllocation.h"

#include "platform/GL.h"

namespace RevisionEngine
{

RenderList::RenderList() : field_1242_a(0), field_1241_b(0), field_1240_c(0), field_1239_d(0.0), field_1238_e(0.0), field_1237_f(0.0), field_1236_g(GLAllocation::createDirectIntBuffer(0x10000)), field_1235_h(false), field_1234_i(false)
{
}

void RenderList::func_861_a(int i, int j, int k, double d, double d1, double d2)
{
    field_1235_h = true;
    field_1236_g.clear();
    field_1242_a = i;
    field_1241_b = j;
    field_1240_c = k;
    field_1239_d = d;
    field_1238_e = d1;
    field_1237_f = d2;
}

bool RenderList::func_862_a(int i, int j, int k)
{
    if (!field_1235_h)
    {
        return false;
    }
    else
    {
        return i == field_1242_a && j == field_1241_b && k == field_1240_c;
    }
}

void RenderList::func_858_a(int i)
{
    field_1236_g.put(static_cast<unsigned int>(i));
    if (field_1236_g.remaining() == 0)
    {
        func_860_a();
    }
}

void RenderList::func_860_a()
{
    if (!field_1235_h)
    {
        return;
    }
    if (!field_1234_i)
    {
        field_1236_g.flip();
        field_1234_i = true;
    }
    if (field_1236_g.remaining() > 0)
    {
        glPushMatrix();
        glTranslatef((float)((double)field_1242_a - field_1239_d), (float)((double)field_1241_b - field_1238_e), (float)((double)field_1240_c - field_1237_f));
        RevisionEngine::platform::glCallLists(field_1236_g);
        glPopMatrix();
    }
}

void RenderList::func_859_b()
{
    field_1235_h = false;
    field_1234_i = false;
}

} // namespace RevisionEngine
