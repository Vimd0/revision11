#include "stats/StatBase.h"

#include "stats/AchievementMap.h"
#include "stats/IStatType.h"
#include "locale/StatCollector.h"
#include "stats/StatList.h"
#include "stats/StatTypeDistance.h"
#include "stats/StatTypeSimple.h"
#include "stats/StatTypeTime.h"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <string>
#include <utility>

namespace RevisionEngine
{

IStatType* StatBase::simpleStatType = new StatTypeSimple();
IStatType* StatBase::timeStatType = new StatTypeTime();
IStatType* StatBase::distanceStatType = new StatTypeDistance();

StatBase::StatBase(int i, const std::string& s, IStatType* istattype) : statId(i), isIndependent(false), statName(s), type(istattype)
{
}

StatBase::StatBase(int i, const std::string& s) : StatBase(i, s, simpleStatType)
{
}

StatBase* StatBase::initIndependentStat()
{
    isIndependent = true;
    return this;
}

StatBase* StatBase::registerStat()
{
    const auto it = StatList::oneShotStats.find(statId);
    if (it != StatList::oneShotStats.end())
    {
        throw std::runtime_error("Duplicate stat id: \"" + it->second->statName + "\" and \"" + statName + "\" at id " + std::to_string(statId));
    }
    StatList::field_25188_a.push_back(this);
    StatList::oneShotStats[statId] = this;
    statGuid = AchievementMap::getGuid(statId);
    return this;
}

bool StatBase::isAchievement()
{
    return false;
}

std::string StatBase::func_27084_a(int i)
{
    return type->format(i);
}

std::string StatBase::func_44020_i()
{
    return statName;
}

std::string StatBase::toString()
{
    return StatCollector::translateToLocal(statName);
}

// Java: NumberFormat.getIntegerInstance(Locale.US).format(int)
std::string StatBase::getNumberFormat(int i)
{
    long long value = i;
    const bool negative = value < 0;
    if (negative)
    {
        value = -value;
    }
    std::string digits = std::to_string(value);
    std::string out;
    for (std::size_t idx = 0; idx < digits.size(); ++idx)
    {
        if (idx > 0 && (digits.size() - idx) % 3 == 0)
        {
            out.push_back(',');
        }
        out.push_back(digits[idx]);
    }
    if (negative)
    {
        out.insert(out.begin(), '-');
    }
    return out;
}

namespace
{

// Unsigned 128-bit counter used for large statistics.
struct UInt128
{
    std::uint64_t lo;
    std::uint64_t hi;

    UInt128() : lo(0), hi(0)
    {
    }
    UInt128(std::uint64_t l, std::uint64_t h) : lo(l), hi(h)
    {
    }
};

UInt128 mul64(std::uint64_t a, std::uint64_t b)
{
    const std::uint64_t aLo = a & 0xFFFFFFFFULL;
    const std::uint64_t aHi = a >> 32U;
    const std::uint64_t bLo = b & 0xFFFFFFFFULL;
    const std::uint64_t bHi = b >> 32U;
    const std::uint64_t p0 = aLo * bLo;
    const std::uint64_t p1 = aLo * bHi;
    const std::uint64_t p2 = aHi * bLo;
    const std::uint64_t p3 = aHi * bHi;
    const std::uint64_t mid = (p0 >> 32U) + (p1 & 0xFFFFFFFFULL) + (p2 & 0xFFFFFFFFULL);
    const std::uint64_t lo = p0 & 0xFFFFFFFFULL | (mid << 32U);
    const std::uint64_t hi = p3 + (p1 >> 32U) + (p2 >> 32U) + (mid >> 32U);
    return UInt128(lo, hi);
}

UInt128 shl128(const UInt128& a, int s)
{
    if (s <= 0)
    {
        return a;
    }
    if (s >= 128)
    {
        return UInt128(0, 0);
    }
    if (s >= 64)
    {
        return UInt128(a.lo << (s - 64), 0);
    }
    return UInt128(a.lo << s, (a.hi << s) | (a.lo >> (64 - s)));
}

UInt128 shr128(const UInt128& a, int s)
{
    if (s <= 0)
    {
        return a;
    }
    if (s >= 128)
    {
        return UInt128(0, 0);
    }
    if (s >= 64)
    {
        return UInt128(a.hi >> (s - 64), 0);
    }
    return UInt128((a.hi << (64 - s)) | (a.lo >> s), a.hi >> s);
}

UInt128 addOne(const UInt128& a)
{
    const std::uint64_t lo = a.lo + 1;
    return UInt128(lo, a.hi + (lo < a.lo ? 1U : 0U));
}

bool less128(const UInt128& a, const UInt128& b)
{
    return a.hi < b.hi || (a.hi == b.hi && a.lo < b.lo);
}

bool equal128(const UInt128& a, const UInt128& b)
{
    return a.lo == b.lo && a.hi == b.hi;
}

std::pair<UInt128, std::uint64_t> divmodSmall(const UInt128& n, std::uint64_t d)
{
    UInt128 q;
    std::uint64_t r = 0;
    for (int i = 127; i >= 0; --i)
    {
        const bool bit = i >= 64 ? ((n.hi >> (i - 64)) & 1U) != 0 : ((n.lo >> i) & 1U) != 0;
        r = (r << 1) | (bit ? 1U : 0U);
        if (r >= d)
        {
            r -= d;
            if (i >= 64)
            {
                q.hi |= 1ULL << (i - 64);
            }
            else
            {
                q.lo |= 1ULL << i;
            }
        }
    }
    return { q, r };
}

std::string toDecimalString(UInt128 n)
{
    if (n.lo == 0 && n.hi == 0)
    {
        return "0";
    }
    std::string s;
    while (n.lo != 0 || n.hi != 0)
    {
        const std::pair<UInt128, std::uint64_t> div = divmodSmall(n, 10);
        s.push_back(static_cast<char>('0' + div.second));
        n = div.first;
    }
    std::reverse(s.begin(), s.end());
    return s;
}

} // namespace

std::string StatBase::getDecimalFormat(double d)
{
    if (d == 0.0)
    {
        return "0.00";
    }
    const bool negative = d < 0.0;
    const double v = negative ? -d : d;
    std::uint64_t bits;
    std::memcpy(&bits, &v, sizeof(bits));
    const std::uint64_t expField = (bits >> 52U) & 0x7FFU;
    const std::uint64_t fraction = bits & 0xFFFFFFFFFFFFFULL;
    std::uint64_t mantissa;
    long long e;
    if (expField == 0)
    {
        mantissa = fraction;
        e = -1022 - 52;
    }
    else
    {
        mantissa = fraction | 0x10000000000000ULL;
        e = static_cast<long long>(expField) - 1023 - 52;
    }
    const UInt128 m100 = mul64(mantissa, 100);
    UInt128 k;
    if (e >= 0)
    {
        k = shl128(m100, static_cast<int>(e));
    }
    else
    {
        k = shr128(m100, static_cast<int>(-e));
    }
    // Decide the rounding by comparing v with the midpoint (2k+1)/200.
    UInt128 lhs;
    UInt128 rhs;
    if (e >= 0)
    {
        lhs = shl128(mul64(mantissa, 200), static_cast<int>(e));
        rhs = addOne(shl128(k, 1));
    }
    else
    {
        lhs = mul64(mantissa, 200);
        rhs = shl128(addOne(shl128(k, 1)), static_cast<int>(-e));
    }
    UInt128 kk = k;
    if (less128(rhs, lhs))
    {
        kk = addOne(k);
    }
    else if (equal128(lhs, rhs))
    {
        if ((k.lo & 1ULL) != 0)
        {
            kk = addOne(k);
        }
    }
    const std::pair<UInt128, std::uint64_t> div = divmodSmall(kk, 100);
    std::string out = toDecimalString(div.first);
    out.push_back('.');
    const std::uint64_t fracPart = div.second;
    if (fracPart < 10)
    {
        out.push_back('0');
    }
    out.append(std::to_string(fracPart));
    if (negative)
    {
        out.insert(out.begin(), '-');
    }
    return out;
}

} // namespace RevisionEngine
