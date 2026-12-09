#pragma once

#include <vector>

#include "platform/GL.h"

namespace RevisionEngine
{

class GLAllocation
{
public:
    GLAllocation() = default;

    static int generateDisplayLists(int i);
    static void generateTextureNames(RevisionEngine::platform::GLIntBuffer& intbuffer);
    static void deleteDisplayLists(int i);
    static void deleteTexturesAndDisplayLists();
    static RevisionEngine::platform::GLByteBuffer createDirectByteBuffer(int i);
    static RevisionEngine::platform::GLIntBuffer createDirectIntBuffer(int i);
    static RevisionEngine::platform::GLFloatBuffer createDirectFloatBuffer(int i);

    static int displayListsSize();
    static int displayListBase(int i);
    static int displayListCount(int i);
    static int textureNamesSize();
    static int textureName(int i);

private:
    static std::vector<int> displayLists;
    static std::vector<int> textureNames;
};

} // namespace RevisionEngine
