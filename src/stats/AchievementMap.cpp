#include "stats/AchievementMap.h"

#include "common/StringTranslate.h"

#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace RevisionEngine
{

AchievementMap* AchievementMap::instance = nullptr;

namespace
{

int parseInt(const std::string& s)
{
    std::size_t k = 0;
    int sign = 1;
    if (s.empty())
    {
        throw std::runtime_error("NumberFormatException");
    }
    if (s[k] == '+' || s[k] == '-')
    {
        if (s[k] == '-')
        {
            sign = -1;
        }
        ++k;
    }
    if (k == s.size())
    {
        throw std::runtime_error("NumberFormatException");
    }
    long long v = 0;
    for (; k < s.size(); ++k)
    {
        if (s[k] < '0' || s[k] > '9')
        {
            throw std::runtime_error("NumberFormatException");
        }
        v = v * 10 + (s[k] - '0');
        if (v * sign < -2147483648LL || v * sign > 2147483647LL)
        {
            throw std::runtime_error("NumberFormatException");
        }
    }
    return static_cast<int>(v * sign);
}

std::vector<std::string> splitComma(const std::string& s)
{
    std::vector<std::string> parts;
    std::size_t start = 0;
    for (std::size_t k = 0; k <= s.size(); ++k)
    {
        if (k == s.size() || s[k] == ',')
        {
            parts.push_back(s.substr(start, k - start));
            start = k + 1;
        }
    }
    while (!parts.empty() && parts.back().empty())
    {
        parts.pop_back();
    }
    return parts;
}

} // namespace

AchievementMap::AchievementMap()
{
    try
    {
        std::ifstream bufferedreader(StringTranslate::resourcePath("achievement/map.txt"), std::ios::binary);
        std::string s;
        while (std::getline(bufferedreader, s))
        {
            if (!s.empty() && s[s.size() - 1] == '\r')
            {
                s.erase(s.size() - 1);
            }
            const std::vector<std::string> as = splitComma(s);
            if (as.size() < 2)
            {
                throw std::runtime_error("ArrayIndexOutOfBoundsException");
            }
            guidMap[parseInt(as[0])] = as[1];
        }
    }
    catch (const std::exception&)
    {
        std::fprintf(stderr, "java.lang.Exception\n");
    }
}

std::string AchievementMap::getGuid(int i)
{
    if (instance == nullptr)
    {
        instance = new AchievementMap();
    }
    const std::map<int, std::string>::const_iterator it = instance->guidMap.find(i);
    if (it == instance->guidMap.end())
    {
        return "";
    }
    return it->second;
}

} // namespace RevisionEngine
