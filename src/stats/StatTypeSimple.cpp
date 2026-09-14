#include "stats/StatTypeSimple.h"

#include "stats/StatBase.h"

namespace RevisionEngine
{

StatTypeSimple::StatTypeSimple() = default;

std::string StatTypeSimple::format(int i)
{
    return StatBase::getNumberFormat(i);
}

} // namespace RevisionEngine
