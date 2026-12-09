#pragma once

#include <vector>

#include "platform/GL.h"

namespace RevisionEngine
{

// Tracks the display lists and texture names owned by the client and allocates GL buffers.
class GLAllocation
{
public:
    GLAllocation() = default;

    static int generateDisplayLists(int i);
    static void generateTextureNames(RevisionEngine::platform::GLIntBuffer& intbuffer);
    static void deleteDisplayLists(int i);
    static RevisionEngine::platform::GLByteBuffer createDirectByteBuffer(int i);
    static RevisionEngine::platform::GLIntBuffer createDirectIntBuffer(int i);
    static RevisionEngine::platform::GLFloatBuffer createDirectFloatBuffer(int i);

private:
    static std::vector<int> displayLists;
    static std::vector<int> textureNames;
};

} // namespace RevisionEngine
