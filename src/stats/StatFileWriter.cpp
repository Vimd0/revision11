#include "stats/StatFileWriter.h"

#include "stats/Achievement.h"
#include "util/json/J_InvalidSyntaxException.h"
#include "util/json/J_JdomParser.h"
#include "util/json/J_JsonNode.h"
#include "util/json/J_JsonRootNode.h"
#include "util/MD5String.h"
#include "client/Session.h"
#include "stats/StatBase.h"
#include "stats/StatList.h"
#include "stats/StatsSyncher.h"

#include <cstdio>

#include "platform/AppPlatform.h"
#include <filesystem>
#include <stdexcept>
#include <string>

namespace RevisionEngine
{

namespace fs = std::filesystem;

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

void appendGuid(std::string& sb, const std::string& statGuid)
{
    if (statGuid.empty())
    {
        sb.append("null");
    }
    else
    {
        sb.append(statGuid);
    }
}

} // namespace

StatFileWriter::StatFileWriter(Session* session, const std::string& file)
{
    field_25102_a.clear();
    field_25101_b.clear();
    field_27189_c = false;
    const std::string file1 = file + "/stats";
    if (!fs::exists(file1))
    {
        std::error_code ec;
        fs::create_directory(file1, ec);
    }
    if (fs::is_directory(file))
    {
        for (const fs::directory_entry& entry : fs::directory_iterator(file))
        {
            const std::string name = entry.path().filename().string();
            if (name.rfind("stats_", 0) != 0 || name.size() < 4 || name.compare(name.size() - 4, 4, ".dat") != 0)
            {
                continue;
            }
            const std::string file3 = file1 + "/" + name;
            if (!fs::exists(file3))
            {
                REV11_LOG_DEBUG("Relocating %s\n", name.c_str());
                std::error_code ec;
                fs::rename(entry.path(), file3, ec);
            }
        }
    }
    statsSyncher = new StatsSyncher(session, this, file1);
}

void StatFileWriter::readStat(StatBase* statbase, int i)
{
    writeStatToMap(field_25101_b, statbase, i);
    writeStatToMap(field_25102_a, statbase, i);
    field_27189_c = true;
}

void StatFileWriter::writeStatToMap(StatMap& map, StatBase* statbase, int i)
{
    const StatMap::iterator it = map.find(statbase);
    const int j = it != map.end() ? it->second : 0;
    map[statbase] = j + i;
}

StatMap StatFileWriter::func_27176_a()
{
    return field_25101_b;
}

void StatFileWriter::func_27179_a(const StatMap* map)
{
    if (map == nullptr)
    {
        return;
    }
    field_27189_c = true;
    for (const StatMap::value_type& kv : *map)
    {
        writeStatToMap(field_25101_b, kv.first, kv.second);
        writeStatToMap(field_25102_a, kv.first, kv.second);
    }
}

void StatFileWriter::func_27180_b(const StatMap* map)
{
    if (map == nullptr)
    {
        return;
    }
    for (const StatMap::value_type& kv : *map)
    {
        StatBase* statbase = kv.first;
        const StatMap::iterator it = field_25101_b.find(statbase);
        const int i = it != field_25101_b.end() ? it->second : 0;
        field_25102_a[statbase] = kv.second + i;
    }
}

void StatFileWriter::func_27187_c(const StatMap* map)
{
    if (map == nullptr)
    {
        return;
    }
    field_27189_c = true;
    for (const StatMap::value_type& kv : *map)
    {
        writeStatToMap(field_25101_b, kv.first, kv.second);
    }
}

StatMap* StatFileWriter::func_27177_a(const std::string& s)
{
    StatMap* hashmap = new StatMap();
    try
    {
        const std::string s1 = "local";
        std::string stringbuilder;
        J_JdomParser jdomparser;
        J_JsonRootNode* j_jsonrootnode = jdomparser.parse(s);
        J_JsonNodeList list = j_jsonrootnode->getArrayNode({ std::string("stats-change") });
        for (J_JsonNode* j_jsonnode : list)
        {
            J_JsonObjectNodeList map = j_jsonnode->getFields();
            if (map.empty())
            {
                throw std::runtime_error("java.util.NoSuchElementException");
            }
            const J_JsonObjectNodeList::value_type& entry = *map.begin();
            const int i = parseInt(entry.first);
            const int j = parseInt(entry.second->getText());
            StatBase* statbase = StatList::getOneShotStat(i);
            if (statbase == nullptr)
            {
                std::printf("%d is not a valid stat\n", i);
            }
            else
            {
                appendGuid(stringbuilder, statbase->statGuid);
                stringbuilder.append(",");
                stringbuilder.append(std::to_string(j));
                stringbuilder.append(",");
                (*hashmap)[statbase] = j;
            }
        }
        MD5String md5string(s1);
        const std::string s2 = md5string.func_27369_a(stringbuilder);
        if (s2 != j_jsonrootnode->getStringValue({ std::string("checksum") }))
        {
            std::printf("CHECKSUM MISMATCH\n");
            return nullptr;
        }
    }
    catch (const J_InvalidSyntaxException&)
    {
        std::fprintf(stderr, "net.minecraft.src.J_InvalidSyntaxException\n");
    }
    return hashmap;
}

std::string StatFileWriter::func_27185_a(const std::string& s, const std::string& s1, const StatMap& map)
{
    std::string stringbuilder;
    std::string stringbuilder1;
    bool flag = true;
    stringbuilder.append("{\r\n");
    // Java: s != null && s1 != null
    if (!s.empty() && !s1.empty())
    {
        stringbuilder.append("  \"user\":{\r\n");
        stringbuilder.append("    \"name\":\"").append(s).append("\",\r\n");
        stringbuilder.append("    \"sessionid\":\"").append(s1).append("\"\r\n");
        stringbuilder.append("  },\r\n");
    }
    stringbuilder.append("  \"stats-change\":[");
    for (const StatMap::value_type& kv : map)
    {
        StatBase* statbase = kv.first;
        if (!flag)
        {
            stringbuilder.append("},");
        }
        else
        {
            flag = false;
        }
        stringbuilder.append("\r\n    {\"").append(std::to_string(statbase->statId)).append("\":").append(std::to_string(kv.second));
        appendGuid(stringbuilder1, statbase->statGuid);
        stringbuilder1.append(",");
        stringbuilder1.append(std::to_string(kv.second));
        stringbuilder1.append(",");
    }
    if (!flag)
    {
        stringbuilder.append("}");
    }
    MD5String md5string(s1);
    stringbuilder.append("\r\n  ],\r\n");
    stringbuilder.append("  \"checksum\":\"").append(md5string.func_27369_a(stringbuilder1)).append("\"\r\n");
    stringbuilder.append("}");
    return stringbuilder;
}

bool StatFileWriter::hasAchievementUnlocked(Achievement* achievement)
{
    return field_25102_a.count(achievement) != 0;
}

bool StatFileWriter::canUnlockAchievement(Achievement* achievement)
{
    return achievement->parentAchievement == nullptr || hasAchievementUnlocked(achievement->parentAchievement);
}

int StatFileWriter::writeStat(StatBase* statbase)
{
    const StatMap::iterator it = field_25102_a.find(statbase);
    return it != field_25102_a.end() ? it->second : 0;
}

void StatFileWriter::func_27175_b()
{
}

void StatFileWriter::syncStats()
{
    statsSyncher->syncStatsFileWithMap(func_27176_a());
}

void StatFileWriter::func_27178_d()
{
    if (field_27189_c && statsSyncher->func_27420_b())
    {
        statsSyncher->beginSendStats(func_27176_a());
    }
    statsSyncher->func_27425_c();
}

} // namespace RevisionEngine
