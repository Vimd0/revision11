#pragma once

namespace RevisionEngine
{

class OpenGlCapsChecker
{
public:
    OpenGlCapsChecker() = default;

    static bool checkARBOcclusion();

private:
    static bool tryCheckOcclusionCapable;
};

} // namespace RevisionEngine
