#include "util/Profiler.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <unordered_map>

namespace RevisionEngine::util
{

namespace
{

std::vector<std::string> sectionList;
std::vector<std::int64_t> timestampList;
std::string profilingSection;
std::unordered_map<std::string, std::int64_t> profilingMap;

std::int64_t nowNanos()
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

bool startsWith(const std::string& s, const std::string& prefix)
{
    return s.rfind(prefix, 0) == 0;
}

} // namespace

bool Profiler::profilingEnabled = false;

void Profiler::clearProfiling()
{
    profilingMap.clear();
}

void Profiler::startSection(const std::string& name)
{
    if (!profilingEnabled)
    {
        return;
    }
    if (!profilingSection.empty())
    {
        profilingSection += ".";
    }
    profilingSection += name;
    sectionList.push_back(profilingSection);
    timestampList.push_back(nowNanos());
}

void Profiler::endSection()
{
    if (!profilingEnabled)
    {
        return;
    }
    const std::int64_t now = nowNanos();
    const std::int64_t start = timestampList.back();
    timestampList.pop_back();
    sectionList.pop_back();
    const std::int64_t elapsed = now - start;
    auto it = profilingMap.find(profilingSection);
    if (it != profilingMap.end())
    {
        it->second += elapsed;
    }
    else
    {
        profilingMap.emplace(profilingSection, elapsed);
    }
    profilingSection = sectionList.empty() ? "" : sectionList.back();
}

std::vector<ProfilerResult> Profiler::getProfilingData(const std::string& section)
{
    if (!profilingEnabled)
    {
        return {};
    }
    const std::string root = section;
    std::int64_t globalTotal = profilingMap.count("root") != 0 ? profilingMap["root"] : 0LL;
    std::int64_t sectionTotal = profilingMap.count(section) != 0 ? profilingMap[section] : -1LL;
    std::vector<ProfilerResult> results;
    std::string prefix = section;
    if (!section.empty())
    {
        prefix += ".";
    }
    std::int64_t childTotal = 0LL;
    for (const auto& entry : profilingMap)
    {
        const std::string& key = entry.first;
        if (key.length() > prefix.length() && startsWith(key, prefix)
            && key.find('.', prefix.length() + 1) == std::string::npos)
        {
            childTotal += entry.second;
        }
    }
    const float floatChildTotal = static_cast<float>(childTotal);
    if (childTotal < sectionTotal)
    {
        childTotal = sectionTotal;
    }
    if (globalTotal < childTotal)
    {
        globalTotal = childTotal;
    }
    for (const auto& entry : profilingMap)
    {
        const std::string& key = entry.first;
        if (key.length() > prefix.length() && startsWith(key, prefix)
            && key.find('.', prefix.length() + 1) == std::string::npos)
        {
            const std::int64_t duration = entry.second;
            const double sectionPercent = (static_cast<double>(duration) * 100.0) / static_cast<double>(childTotal);
            const double globalPercent = (static_cast<double>(duration) * 100.0) / static_cast<double>(globalTotal);
            results.emplace_back(key.substr(prefix.length()), sectionPercent, globalPercent);
        }
    }
    for (auto& entry : profilingMap)
    {
        entry.second = (entry.second * 999LL) / 1000LL;
    }
    if (static_cast<float>(childTotal) > floatChildTotal)
    {
        const float diff = static_cast<float>(childTotal) - floatChildTotal;
        results.emplace_back("unspecified", (static_cast<double>(diff) * 100.0) / static_cast<double>(childTotal), (static_cast<double>(diff) * 100.0) / static_cast<double>(globalTotal));
    }
    std::sort(results.begin(), results.end(), [](const ProfilerResult& a, const ProfilerResult& b)
    {
        return a.compareProfilerResult(b) < 0;
    });
    results.insert(results.begin(), ProfilerResult(root, 100.0, (static_cast<double>(childTotal) * 100.0) / static_cast<double>(globalTotal)));
    return results;
}

void Profiler::endStartSection(const std::string& name)
{
    endSection();
    startSection(name);
}

} // namespace RevisionEngine::util
