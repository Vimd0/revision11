#pragma once

#include "stats/IStatType.h"

namespace RevisionEngine
{

class StatTypeTime : public IStatType
{
public:
    StatTypeTime();
    std::string format(int i) override;
};

} // namespace RevisionEngine
