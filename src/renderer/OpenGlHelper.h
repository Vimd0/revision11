#pragma once

#include "platform/GL.h"

namespace RevisionEngine
{

class OpenGlHelper
{
public:
    OpenGlHelper() = default;

    static int lightmapDisabled;
    static int lightmapEnabled;

    static void initializeTextures();
    static void setActiveTexture(int i);
    static void setClientActiveTexture(int i);
    static void setLightmapTextureCoords(int i, float f, float f1);

    // Harness accessor for Java's private useMultitextureARB
    static bool isUsingMultitextureARB();

private:
    static bool useMultitextureARB;
};

} // namespace RevisionEngine
