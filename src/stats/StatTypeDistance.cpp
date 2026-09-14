#include "stats/StatTypeDistance.h"

#include "stats/StatBase.h"

#include <string>

namespace RevisionEngine
{

StatTypeDistance::StatTypeDistance() = default;

std::string StatTypeDistance::format(int i)
{
    const int j = i;
    const double d = static_cast<double>(j) / 100.0;
    const double d1 = d / 1000.0;
    if (d1 > 0.5)
    {
        return StatBase::getDecimalFormat(d1) + " km";
    }
    if (d > 0.5)
    {
        return StatBase::getDecimalFormat(d) + " m";
    }
    return std::to_string(i) + " cm";
}

} // namespace RevisionEngine
