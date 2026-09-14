#include "common/StringTranslate.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace RevisionEngine
{

namespace
{

std::string stripTrailingCarriageReturn(const std::string& line)
{
    if (!line.empty() && line[line.size() - 1] == '\r')
    {
        return line.substr(0, line.size() - 1);
    }
    return line;
}

std::string trim(const std::string& line)
{
    std::size_t begin = 0;
    while (begin < line.size() && static_cast<unsigned char>(line[begin]) <= 0x20U)
    {
        ++begin;
    }
    std::size_t end = line.size();
    while (end > begin && static_cast<unsigned char>(line[end - 1]) <= 0x20U)
    {
        --end;
    }
    return line.substr(begin, end - begin);
}

// Mirrors Java "s.split(\"=\")" (trailing empty parts are dropped, interior kept).
bool splitEquals(const std::string& line, std::string& key, std::string& value)
{
    std::size_t equalsCount = 0;
    for (const char c : line)
    {
        if (c == '=')
        {
            ++equalsCount;
        }
    }
    if (equalsCount == 0)
    {
        return false;
    }
    std::size_t trailingRun = 0;
    for (std::size_t i = line.size(); i > 0 && line[i - 1] == '='; --i)
    {
        ++trailingRun;
    }
    if (equalsCount + 1 - trailingRun != 2)
    {
        return false;
    }
    const std::size_t firstEquals = line.find('=');
    key = line.substr(0, firstEquals);
    value = line.substr(firstEquals + 1);
    return true;
}

bool readTextFile(const std::string& path, std::string& contents)
{
    std::ifstream in(path, std::ios::binary);
    if (!in)
    {
        return false;
    }
    contents.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    return true;
}

std::string getProperty(const std::map<std::string, std::string>& table, const std::string& key, const std::string& def)
{
    const auto it = table.find(key);
    if (it != table.end())
    {
        return it->second;
    }
    return def;
}

// Java flags values containing any UTF-16 code unit >= 256, i.e. code point >= U+0100.
// In UTF-8 every code point >= U+0100 begins with a lead byte >= 0xC4.
bool hasWideChar(const std::string& value)
{
    for (const char c : value)
    {
        if (static_cast<unsigned char>(c) >= 0xC4U)
        {
            return true;
        }
    }
    return false;
}

} // namespace

std::string StringTranslate::resourceRoot = "resource";

StringTranslate* StringTranslate::getInstance()
{
    static StringTranslate instance;
    return &instance;
}

void StringTranslate::setResourceRoot(const std::string& root)
{
    resourceRoot = root;
}

StringTranslate::StringTranslate()
{
    func_44021_d();
    func_44023_a("en_US");
}

std::string StringTranslate::resourcePath(const std::string& resource)
{
    return resourceRoot + "/" + resource;
}

void StringTranslate::func_44021_d()
{
    std::map<std::string, std::string> treemap;
    std::string contents;
    if (!readTextFile(resourcePath("lang/languages.txt"), contents))
    {
        std::fprintf(stderr, "StringTranslate: IOException loading /lang/languages.txt\n");
        return;
    }
    std::size_t pos = 0;
    while (pos <= contents.size())
    {
        const std::size_t newline = contents.find('\n', pos);
        const std::string line = stripTrailingCarriageReturn(contents.substr(pos, newline == std::string::npos ? std::string::npos : newline - pos));
        std::string key;
        std::string value;
        if (splitEquals(line, key, value))
        {
            treemap[key] = value;
        }
        if (newline == std::string::npos)
        {
            break;
        }
        pos = newline + 1;
    }
    field_44027_c = treemap;
}

const std::map<std::string, std::string>& StringTranslate::func_44022_b()
{
    return field_44027_c;
}

void StringTranslate::func_44025_a(std::map<std::string, std::string>& table, const std::string& lang)
{
    const std::string path = resourcePath("lang/" + lang + ".lang");
    std::string contents;
    if (!readTextFile(path, contents))
    {
        throw std::runtime_error("StringTranslate: IOException opening " + path);
    }
    std::size_t pos = 0;
    while (pos <= contents.size())
    {
        const std::size_t newline = contents.find('\n', pos);
        const std::string line = trim(contents.substr(pos, newline == std::string::npos ? std::string::npos : newline - pos));
        if (!line.empty() && line[0] != '#')
        {
            std::string key;
            std::string value;
            if (splitEquals(line, key, value))
            {
                table[key] = value;
            }
        }
        if (newline == std::string::npos)
        {
            break;
        }
        pos = newline + 1;
    }
}

void StringTranslate::func_44023_a(const std::string& var1)
{
    if (var1 != field_44026_d)
    {
        std::map<std::string, std::string> var2;

        try
        {
            func_44025_a(var2, "en_US");
        }
        catch (const std::runtime_error&)
        {
            // IOException swallowed by Java's empty catch block.
        }

        field_46111_e = false;
        if (var1 != "en_US")
        {
            try
            {
                func_44025_a(var2, var1);
                for (const auto& entry : var2)
                {
                    if (hasWideChar(entry.second))
                    {
                        field_46111_e = true;
                        break;
                    }
                }
            }
            catch (const std::runtime_error& e)
            {
                std::fprintf(stderr, "%s\n", e.what());
                return;
            }
        }

        field_44026_d = var1;
        translateTable = std::move(var2);
    }
}

const std::string& StringTranslate::func_44024_c()
{
    return field_44026_d;
}

bool StringTranslate::func_46110_d()
{
    return field_46111_e;
}

std::string StringTranslate::translateKey(const std::string& s)
{
    return getProperty(translateTable, s, s);
}

std::string StringTranslate::translateKeyFormat(const std::string& s, const std::vector<std::string>& aobj)
{
    const std::string s1 = getProperty(translateTable, s, s);
    std::string result;
    result.reserve(s1.size());
    std::size_t nextArgument = 0;
    for (std::size_t i = 0; i < s1.size(); ++i)
    {
        const char c = s1[i];
        if (c != '%')
        {
            result.push_back(c);
            continue;
        }
        if (i + 1 >= s1.size())
        {
            result.push_back('%');
            break;
        }
        char conversion = s1[++i];
        if (conversion == '%')
        {
            result.push_back('%');
            continue;
        }
        std::size_t argumentIndex = 0;
        bool positional = false;
        std::size_t j = i;
        while (j < s1.size() && s1[j] >= '0' && s1[j] <= '9')
        {
            argumentIndex = argumentIndex * 10 + static_cast<std::size_t>(s1[j] - '0');
            ++j;
        }
        if (j < s1.size() && s1[j] == '$')
        {
            positional = true;
            i = j + 1;
            if (i >= s1.size())
            {
                result.push_back('%');
                break;
            }
            conversion = s1[i];
        }
        if (conversion == 's')
        {
            const std::size_t argIndex = positional ? argumentIndex - 1 : nextArgument++;
            if (argIndex < aobj.size())
            {
                result += aobj[argIndex];
            }
        }
        else
        {
            result.push_back('%');
            result.push_back(conversion);
        }
    }
    return result;
}

std::string StringTranslate::translateNamedKey(const std::string& s)
{
    return getProperty(translateTable, s + ".name", "");
}

bool StringTranslate::func_46109_d(const std::string& s)
{
    return s == "ar_SA" || s == "he_IL";
}

} // namespace RevisionEngine
