#pragma once

#include "platform/GLTypes.h"

namespace RevisionEngine
{

class RenderHelper
{
public:
    static void disableStandardItemLighting();
    static void enableStandardItemLighting();
    static void func_41089_c();

private:
    RenderHelper();

    static RevisionEngine::platform::GLFloatBuffer setColorBuffer(double d, double d1, double d2, double d3);
    static RevisionEngine::platform::GLFloatBuffer setColorBuffer(float f, float f1, float f2, float f3);

    static RevisionEngine::platform::GLFloatBuffer colorBuffer;
};

} // namespace RevisionEngine
