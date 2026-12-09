#pragma once

#include <string>

namespace RevisionEngine
{

class IStatType;

// Base statistic with an id, name and formatter.
class StatBase
{
public:
    const int statId;
    bool isIndependent;
    std::string statGuid;

    StatBase(int i, const std::string& s, IStatType* istattype);
    StatBase(int i, const std::string& s);

    virtual StatBase* initIndependentStat();
    virtual StatBase* registerStat();
    virtual bool isAchievement();

    std::string func_27084_a(int i);
    std::string func_44020_i();
    std::string toString();

    static std::string getNumberFormat(int i);
    static std::string getDecimalFormat(double d);

    static IStatType* simpleStatType;
    static IStatType* timeStatType;
    static IStatType* distanceStatType;

private:
    std::string statName;
    IStatType* type;
};

} // namespace RevisionEngine
