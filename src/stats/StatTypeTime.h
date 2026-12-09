#pragma once

#include "stats/IStatType.h"

namespace RevisionEngine
{

// Formats a time statistic in hours, minutes or days.
class StatTypeTime : public IStatType
{
public:
    StatTypeTime();
    std::string format(int i) override;
};

} // namespace RevisionEngine
