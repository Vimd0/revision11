#include "client/renderer/OpenGlHelper.h"

namespace RevisionEngine
{

int OpenGlHelper::lightmapDisabled;
int OpenGlHelper::lightmapEnabled;
bool OpenGlHelper::useMultitextureARB = false;

void OpenGlHelper::initializeTextures()
{
    RevisionEngine::platform::GLCapabilities caps = RevisionEngine::platform::glbGetCapabilities();
    OpenGlHelper::useMultitextureARB = caps.arbMultitexture && !caps.openGL13;
    if (OpenGlHelper::useMultitextureARB)
    {
        OpenGlHelper::lightmapDisabled = 33984;
        OpenGlHelper::lightmapEnabled = 33985;
    }
    else
    {
        OpenGlHelper::lightmapDisabled = 33984;
        OpenGlHelper::lightmapEnabled = 33985;
    }
}

void OpenGlHelper::setActiveTexture(int i)
{
    if (OpenGlHelper::useMultitextureARB)
    {
        glActiveTexture(static_cast<GLBuint>(i));
    }
    else
    {
        glActiveTexture(static_cast<GLBuint>(i));
    }
}

void OpenGlHelper::setClientActiveTexture(int i)
{
    if (OpenGlHelper::useMultitextureARB)
    {
        glClientActiveTexture(static_cast<GLBuint>(i));
    }
    else
    {
        glClientActiveTexture(static_cast<GLBuint>(i));
    }
}

void OpenGlHelper::setLightmapTextureCoords(int i, float f, float f1)
{
    if (OpenGlHelper::useMultitextureARB)
    {
        glMultiTexCoord2f(static_cast<GLBuint>(i), f, f1);
    }
    else
    {
        glMultiTexCoord2f(static_cast<GLBuint>(i), f, f1);
    }
}

bool OpenGlHelper::isUsingMultitextureARB()
{
    return OpenGlHelper::useMultitextureARB;
}

} // namespace RevisionEngine
