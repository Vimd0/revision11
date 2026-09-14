#include "util/IntCache.h"

#include <memory>
#include <vector>

namespace RevisionEngine::util
{

namespace
{

int intCacheSize = 256;
std::vector<std::unique_ptr<int[]>> freeSmallArrays;
std::vector<std::unique_ptr<int[]>> inUseSmallArrays;
std::vector<std::unique_ptr<int[]>> freeLargeArrays;
std::vector<std::unique_ptr<int[]>> inUseLargeArrays;
std::vector<std::unique_ptr<int[]>> retiredLargeArrays;

} // namespace

int* IntCache::getIntCache(int size)
{
    if (size <= 256)
    {
        if (freeSmallArrays.empty())
        {
            auto array = std::make_unique<int[]>(256);
            int* ptr = array.get();
            inUseSmallArrays.push_back(std::move(array));
            return ptr;
        }
        auto array = std::move(freeSmallArrays.back());
        freeSmallArrays.pop_back();
        int* ptr = array.get();
        inUseSmallArrays.push_back(std::move(array));
        return ptr;
    }
    if (size > intCacheSize)
    {
        intCacheSize = size;
        freeLargeArrays.clear();
        for (auto& array : inUseLargeArrays)
        {
            retiredLargeArrays.push_back(std::move(array));
        }
        inUseLargeArrays.clear();
        auto array = std::make_unique<int[]>(intCacheSize);
        int* ptr = array.get();
        inUseLargeArrays.push_back(std::move(array));
        return ptr;
    }
    if (freeLargeArrays.empty())
    {
        auto array = std::make_unique<int[]>(intCacheSize);
        int* ptr = array.get();
        inUseLargeArrays.push_back(std::move(array));
        return ptr;
    }
    auto array = std::move(freeLargeArrays.back());
    freeLargeArrays.pop_back();
    int* ptr = array.get();
    inUseLargeArrays.push_back(std::move(array));
    return ptr;
}

void IntCache::resetIntCache()
{
    if (!freeLargeArrays.empty())
    {
        freeLargeArrays.pop_back();
    }
    if (!freeSmallArrays.empty())
    {
        freeSmallArrays.pop_back();
    }
    for (auto& array : inUseLargeArrays)
    {
        freeLargeArrays.push_back(std::move(array));
    }
    for (auto& array : inUseSmallArrays)
    {
        freeSmallArrays.push_back(std::move(array));
    }
    inUseLargeArrays.clear();
    inUseSmallArrays.clear();
}

} // namespace RevisionEngine::util
