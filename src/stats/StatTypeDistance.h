#pragma once

#include "stats/IStatType.h"

namespace RevisionEngine
{

// Formats a distance statistic in metres.
class StatTypeDistance : public IStatType
{
public:
    StatTypeDistance();
    std::string format(int i) override;
};

} // namespace RevisionEngine
