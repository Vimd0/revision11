#include "stats/StatBasic.h"

#include "stats/IStatType.h"
#include "stats/StatList.h"

namespace RevisionEngine
{

StatBasic::StatBasic(int i, const std::string& s, IStatType* istattype) : StatBase(i, s, istattype)
{
}

StatBasic::StatBasic(int i, const std::string& s) : StatBase(i, s)
{
}

StatBase* StatBasic::registerStat()
{
    StatBase::registerStat();
    StatList::generalStats.push_back(this);
    return this;
}

} // namespace RevisionEngine
