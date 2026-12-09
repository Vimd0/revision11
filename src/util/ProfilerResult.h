#pragma once

#include <string>

namespace RevisionEngine::util
{

// One named profiling section with its share of frame time.
class ProfilerResult
{
public:
    std::string name;
    double sectionPercentage;
    double globalPercentage;

    ProfilerResult(const std::string& name, double sectionPercentage, double globalPercentage);

    int compareProfilerResult(const ProfilerResult& other) const;
    int getDisplayColor() const;
};

} // namespace RevisionEngine::util
