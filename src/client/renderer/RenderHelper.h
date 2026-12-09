#pragma once

#include "platform/GLTypes.h"

namespace RevisionEngine
{

// Sets up the standard item lighting and the translucent HUD blend state.
class RenderHelper
{
public:
    static void disableStandardItemLighting();
    static void enableStandardItemLighting(bool directionalShading = true);
    static void func_41089_c();

    static bool guiItemShading;
    static float guiItemFaceShade(float normalY);

    static bool hudAlphaBlendActive;
    static float hudAlphaValue;
    static void beginHudAlphaBlend(float alpha);
    static void endHudAlphaBlend();
    static void restoreHudAlphaBlend();

private:
    RenderHelper();

    static RevisionEngine::platform::GLFloatBuffer setColorBuffer(double d, double d1, double d2, double d3);
    static RevisionEngine::platform::GLFloatBuffer setColorBuffer(float f, float f1, float f2, float f3);

    static RevisionEngine::platform::GLFloatBuffer colorBuffer;
};

} // namespace RevisionEngine
