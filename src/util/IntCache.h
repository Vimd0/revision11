#pragma once

namespace RevisionEngine::util
{

class IntCache
{
public:
    static int* getIntCache(int size);
    static void resetIntCache();
};

} // namespace RevisionEngine::util
