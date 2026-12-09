#pragma once

namespace RevisionEngine
{

// Checks at startup whether the OpenGL driver supports ARB occlusion queries.
class OpenGlCapsChecker
{
public:
    OpenGlCapsChecker() = default;

    static bool checkARBOcclusion();

private:
    static bool tryCheckOcclusionCapable;
};

} // namespace RevisionEngine
