#pragma once

#include "stats/IStatType.h"

namespace RevisionEngine
{

// Formats a plain statistic value.
class StatTypeSimple : public IStatType
{
public:
    StatTypeSimple();
    std::string format(int i) override;
};

} // namespace RevisionEngine
