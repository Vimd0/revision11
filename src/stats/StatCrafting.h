#pragma once

#include "stats/StatBase.h"

namespace RevisionEngine
{

// Statistic for a crafted item or block.
class StatCrafting : public StatBase
{
public:
    StatCrafting(int i, const std::string& s, int j);

    int func_25072_b();

private:
    const int field_25073_a;
};

} // namespace RevisionEngine
