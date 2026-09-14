#pragma once

#include "stats/IStatType.h"

namespace RevisionEngine
{

class StatTypeDistance : public IStatType
{
public:
    StatTypeDistance();
    std::string format(int i) override;
};

} // namespace RevisionEngine
