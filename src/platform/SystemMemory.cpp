#include "platform/SystemMemory.h"

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <psapi.h>
#elif defined(__APPLE__) || defined(__unix__) || defined(__linux__)
#include <unistd.h>
#endif

#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>

namespace RevisionEngine::platform
{

namespace
{

#if !defined(_WIN32)

// Reads a "Key: <value> kB" line from /proc/meminfo and returns value * 1024.
// Returns false when the key is absent.
bool readMemInfoKb(const char* key, std::uint64_t& outBytes)
{
    std::ifstream meminfo("/proc/meminfo");
    if (!meminfo)
    {
        return false;
    }
    const std::size_t keyLength = std::strlen(key);
    std::string line;
    while (std::getline(meminfo, line))
    {
        if (line.compare(0, keyLength, key) != 0)
        {
            continue;
        }
        std::uint64_t valueKb = 0;
        if (std::sscanf(line.c_str() + keyLength, " %llu", reinterpret_cast<unsigned long long*>(&valueKb)) == 1)
        {
            outBytes = valueKb * 1024ULL;
            return true;
        }
    }
    return false;
}

// Resident-set / committed size of the current process, in bytes.
std::uint64_t currentProcessMemory()
{
#if defined(__linux__)
    std::ifstream statm("/proc/self/statm");
    if (statm)
    {
        unsigned long long totalPages = 0;
        unsigned long long residentPages = 0;
        if (statm >> totalPages >> residentPages)
        {
            const long pageSize = ::sysconf(_SC_PAGESIZE);
            if (pageSize > 0)
            {
                return static_cast<std::uint64_t>(residentPages) * static_cast<std::uint64_t>(pageSize);
            }
        }
    }
#endif
    return 0;
}

std::uint64_t totalPhysicalMemory()
{
    std::uint64_t memTotal = 0;
    if (readMemInfoKb("MemTotal:", memTotal))
    {
        return memTotal;
    }
    const long pages = ::sysconf(_SC_PHYS_PAGES);
    const long pageSize = ::sysconf(_SC_PAGESIZE);
    if (pages > 0 && pageSize > 0)
    {
        return static_cast<std::uint64_t>(pages) * static_cast<std::uint64_t>(pageSize);
    }
    return 0;
}

std::uint64_t availablePhysicalMemory()
{
    std::uint64_t memAvailable = 0;
    if (readMemInfoKb("MemAvailable:", memAvailable))
    {
        return memAvailable;
    }
    std::uint64_t memFree = 0;
    if (readMemInfoKb("MemFree:", memFree))
    {
        return memFree;
    }
    return 0;
}

#endif // !_WIN32

} // namespace

void getProcessMemory(std::uint64_t& maxMemory, std::uint64_t& totalMemory, std::uint64_t& freeMemory)
{
    maxMemory = 0;
    totalMemory = 0;
    freeMemory = 0;

#if defined(_WIN32)
    MEMORYSTATUSEX memoryStatusEx;
    memoryStatusEx.dwLength = sizeof(MEMORYSTATUSEX);
    if (!GlobalMemoryStatusEx(&memoryStatusEx))
    {
        return;
    }
    maxMemory = memoryStatusEx.ullTotalPhys;

    PROCESS_MEMORY_COUNTERS_EX processMemoryCounters;
    processMemoryCounters.cb = sizeof(PROCESS_MEMORY_COUNTERS_EX);
    if (GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&processMemoryCounters), sizeof(PROCESS_MEMORY_COUNTERS_EX)))
    {
        totalMemory = processMemoryCounters.WorkingSetSize;
        const std::uint64_t privateCommit = processMemoryCounters.PrivateUsage;
        freeMemory = totalMemory > privateCommit ? totalMemory - privateCommit : 0;
    }
    else
    {
        totalMemory = memoryStatusEx.ullTotalPhys - memoryStatusEx.ullAvailPhys;
        freeMemory = memoryStatusEx.ullAvailPhys;
    }
#else
    const std::uint64_t physical = totalPhysicalMemory();
    maxMemory = physical;
    if (physical == 0)
    {
        // Nothing to report; leave the totals at zero rather than guessing.
        return;
    }
    const std::uint64_t processBytes = currentProcessMemory();
    totalMemory = processBytes > 0 ? processBytes : physical;
    const std::uint64_t available = availablePhysicalMemory();
    freeMemory = available > 0 ? available : (totalMemory < physical ? physical - totalMemory : 0);
#endif
}

} // namespace RevisionEngine::platform