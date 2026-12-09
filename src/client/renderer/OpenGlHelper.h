#pragma once

#include "platform/GL.h"

namespace RevisionEngine
{

// Wraps the multi-texture calls and keeps the lightmap texture units in sync.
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

private:
    static bool useMultitextureARB;
};

} // namespace RevisionEngine
