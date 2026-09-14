#include "stats/StatCrafting.h"

namespace RevisionEngine
{

StatCrafting::StatCrafting(int i, const std::string& s, int j) : StatBase(i, s), field_25073_a(j)
{
}

int StatCrafting::func_25072_b()
{
    return field_25073_a;
}

} // namespace RevisionEngine
