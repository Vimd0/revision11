#pragma once

#include "util/ProfilerResult.h"

#include <string>
#include <vector>

namespace RevisionEngine::util
{

class Profiler
{
public:
    static bool profilingEnabled;

    static void clearProfiling();
    static void startSection(const std::string& name);
    static void endSection();
    static std::vector<ProfilerResult> getProfilingData(const std::string& section);
    static void endStartSection(const std::string& name);
};

} // namespace RevisionEngine::util
