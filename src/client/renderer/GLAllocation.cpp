#include "client/renderer/GLAllocation.h"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <stdexcept>

namespace RevisionEngine
{

std::vector<int> GLAllocation::displayLists;
std::vector<int> GLAllocation::textureNames;

int GLAllocation::generateDisplayLists(int i)
{
    GLBuint j = glGenLists(i);
    displayLists.push_back(static_cast<int>(j));
    displayLists.push_back(i);
    return static_cast<int>(j);
}

void GLAllocation::generateTextureNames(RevisionEngine::platform::GLIntBuffer& intbuffer)
{
    int count = static_cast<int>(intbuffer.remaining());
    glGenTextures(count, intbuffer.ptr());
    for (int i = static_cast<int>(intbuffer.position); i < static_cast<int>(intbuffer.limit); i++)
    {
        textureNames.push_back(static_cast<int>(intbuffer.get(i)));
    }
}

void GLAllocation::deleteDisplayLists(int i)
{
    std::vector<int>::iterator it = std::find(displayLists.begin(), displayLists.end(), i);
    if (it == displayLists.end())
    {
        // Java: displayLists.get(-1) on an ArrayList throws
        // ArrayIndexOutOfBoundsException with message "-1".
        throw std::out_of_range("-1");
    }
    std::size_t j = static_cast<std::size_t>(std::distance(displayLists.begin(), it));
    glDeleteLists(static_cast<GLBuint>(displayLists[j]), displayLists[j + 1]);
    displayLists.erase(displayLists.begin() + static_cast<std::ptrdiff_t>(j));
    displayLists.erase(displayLists.begin() + static_cast<std::ptrdiff_t>(j));
}

RevisionEngine::platform::GLByteBuffer GLAllocation::createDirectByteBuffer(int i)
{
    return RevisionEngine::platform::GLByteBuffer(static_cast<std::size_t>(i));
}

RevisionEngine::platform::GLIntBuffer GLAllocation::createDirectIntBuffer(int i)
{
    return createDirectByteBuffer(i << 2).asIntBuffer();
}

RevisionEngine::platform::GLFloatBuffer GLAllocation::createDirectFloatBuffer(int i)
{
    return createDirectByteBuffer(i << 2).asFloatBuffer();
}

} // namespace RevisionEngine
