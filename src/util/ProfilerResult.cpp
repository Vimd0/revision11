#include "util/ProfilerResult.h"

namespace RevisionEngine::util
{

namespace
{

int javaStringHash(const std::string& s)
{
    int h = 0;
    for (char c : s)
    {
        h = 31 * h + static_cast<unsigned char>(c);
    }
    return h;
}

} // namespace

ProfilerResult::ProfilerResult(const std::string& name, double sectionPercentage, double globalPercentage) : name(name), sectionPercentage(sectionPercentage), globalPercentage(globalPercentage)
{
}

int ProfilerResult::compareProfilerResult(const ProfilerResult& other) const
{
    if (other.sectionPercentage < sectionPercentage)
    {
        return -1;
    }
    if (other.sectionPercentage > sectionPercentage)
    {
        return 1;
    }
    return name.compare(other.name);
}

int ProfilerResult::getDisplayColor() const
{
    return (javaStringHash(name) & 0xaaaaaa) + 0x444444;
}

} // namespace RevisionEngine::util
