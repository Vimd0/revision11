#pragma once

namespace RevisionEngine::util
{

// Thread-local pool of reusable int arrays for level generation.
class IntCache
{
public:
    static int* getIntCache(int size);
    static void resetIntCache();
};

} // namespace RevisionEngine::util
