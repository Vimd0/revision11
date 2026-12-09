#include "client/renderer/OpenGlCapsChecker.h"

#include "platform/GL.h"

namespace RevisionEngine
{

bool OpenGlCapsChecker::tryCheckOcclusionCapable = true;

bool OpenGlCapsChecker::checkARBOcclusion()
{
    return OpenGlCapsChecker::tryCheckOcclusionCapable && RevisionEngine::platform::glbGetCapabilities().arbOcclusionQuery;
}

} // namespace RevisionEngine
