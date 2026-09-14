#include "stats/StatTypeTime.h"

#include "stats/StatBase.h"

#include <charconv>
#include <cstring>
#include <string>

namespace RevisionEngine
{

namespace
{

std::string doubleToString(double d)
{
    if (d == 0.0)
    {
        return "0.0";
    }
    bool negative = d < 0.0;
    if (negative)
    {
        d = -d;
    }
    char buffer[64];
    const std::to_chars_result result = std::to_chars(buffer, buffer + sizeof(buffer), d, std::chars_format::general);
    const std::string repr(buffer, result.ptr);
    const std::size_t ePos = repr.find_first_of("eE");
    std::string mantissa = ePos == std::string::npos ? repr : repr.substr(0, ePos);
    int exp10 = 0;
    if (ePos != std::string::npos)
    {
        std::string expStr = repr.substr(ePos + 1);
        int sign = 1;
        if (!expStr.empty() && (expStr[0] == '+' || expStr[0] == '-'))
        {
            if (expStr[0] == '-')
            {
                sign = -1;
            }
            expStr = expStr.substr(1);
        }
        for (const char c : expStr)
        {
            exp10 = exp10 * 10 + (c - '0');
        }
        exp10 *= sign;
    }
    const std::size_t dotPos = mantissa.find('.');
    const std::ptrdiff_t pointIndex = dotPos == std::string::npos ? static_cast<std::ptrdiff_t>(mantissa.size()) : static_cast<std::ptrdiff_t>(dotPos);
    std::string digits = mantissa;
    if (dotPos != std::string::npos)
    {
        digits.erase(dotPos, 1);
    }
    std::size_t leading = 0;
    while (leading < digits.size() && digits[leading] == '0')
    {
        ++leading;
    }
    digits.erase(0, leading);
    while (!digits.empty() && digits[digits.size() - 1] == '0')
    {
        digits.erase(digits.size() - 1);
    }
    const int e = static_cast<int>(pointIndex - static_cast<std::ptrdiff_t>(leading) - 1) + exp10;
    std::string out;
    if (e < -3 || e >= 7)
    {
        out.push_back(digits[0]);
        if (digits.size() > 1)
        {
            out.push_back('.');
            out.append(digits, 1, std::string::npos);
        }
        else
        {
            out.append(".0");
        }
        out.push_back('E');
        if (e >= 0)
        {
            out.append(std::to_string(e));
        }
        else
        {
            out.push_back('-');
            out.append(std::to_string(-e));
        }
    }
    else if (e >= 0)
    {
        const std::size_t intLen = static_cast<std::size_t>(e) + 1;
        if (digits.size() <= intLen)
        {
            out.append(digits);
            out.append(intLen - digits.size(), '0');
            out.append(".0");
        }
        else
        {
            out.append(digits, 0, intLen);
            out.push_back('.');
            out.append(digits, intLen, std::string::npos);
        }
    }
    else
    {
        out.append("0.");
        out.append(static_cast<std::size_t>(-e - 1), '0');
        out.append(digits);
    }
    if (negative)
    {
        out.insert(out.begin(), '-');
    }
    return out;
}

} // namespace

StatTypeTime::StatTypeTime() = default;

std::string StatTypeTime::format(int i)
{
    const double d = static_cast<double>(i) / 20.0;
    const double d1 = d / 60.0;
    const double d2 = d1 / 60.0;
    const double d3 = d2 / 24.0;
    const double d4 = d3 / 365.0;
    if (d4 > 0.5)
    {
        return StatBase::getDecimalFormat(d4) + " y";
    }
    if (d3 > 0.5)
    {
        return StatBase::getDecimalFormat(d3) + " d";
    }
    if (d2 > 0.5)
    {
        return StatBase::getDecimalFormat(d2) + " h";
    }
    if (d1 > 0.5)
    {
        return StatBase::getDecimalFormat(d1) + " m";
    }
    return doubleToString(d) + " s";
}

} // namespace RevisionEngine
