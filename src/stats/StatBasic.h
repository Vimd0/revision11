#pragma once

#include "stats/StatBase.h"

namespace RevisionEngine
{

class IStatType;

// Simple statistic with no special formatting.
class StatBasic : public StatBase
{
public:
    StatBasic(int i, const std::string& s, IStatType* istattype);
    StatBasic(int i, const std::string& s);

    StatBase* registerStat() override;
};

} // namespace RevisionEngine
