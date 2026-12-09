#include "stats/AchievementMap.h"

#include "util/json/J_JdomParser.h"
#include "util/json/J_JsonNode.h"
#include "util/json/J_JsonRootNode.h"
#include "locale/StringTranslate.h"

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

} // namespace

AchievementMap::AchievementMap()
{
    try
    {
        std::ifstream bufferedreader(StringTranslate::resourcePath("achievement/map.json"), std::ios::binary);
        if (!bufferedreader)
        {
            throw std::runtime_error("FileNotFoundException");
        }
        std::string data((std::istreambuf_iterator<char>(bufferedreader)), std::istreambuf_iterator<char>());
        J_JdomParser jdomparser;
        J_JsonRootNode* j_jsonrootnode = jdomparser.parse(data);
        const J_JsonObjectNodeList map = j_jsonrootnode->getFields();
        for (const auto& entry : map)
        {
            guidMap[parseInt(entry.first)] = entry.second->getText();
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
