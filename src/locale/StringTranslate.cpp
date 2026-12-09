#include "locale/StringTranslate.h"

#include "util/json/J_JdomParser.h"
#include "util/json/J_JsonNode.h"
#include "util/json/J_JsonRootNode.h"

#include <cstdio>

#include "platform/AppPlatform.h"
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace RevisionEngine
{

namespace
{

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

std::vector<std::string> StringTranslate::resourceRootList = {"resource"};

StringTranslate* StringTranslate::getInstance()
{
    static StringTranslate instance;
    return &instance;
}

void StringTranslate::setResourceRoots(const std::vector<std::string>& roots)
{
    resourceRootList = roots;
    if (resourceRootList.empty())
    {
        resourceRootList.push_back("resource");
    }
}

const std::vector<std::string>& StringTranslate::resourceRoots()
{
    return resourceRootList;
}

StringTranslate::StringTranslate()
{
    func_44021_d();
    func_44023_a("en_US");
}

std::string StringTranslate::resourcePath(const std::string& resource)
{
    std::error_code ec;
    for (const std::string& root : resourceRootList)
    {
        const std::string candidate = root + "/" + resource;
        if (std::filesystem::exists(candidate, ec) && !ec)
        {
            return candidate;
        }
    }
    // Nothing found: return the highest-priority location so callers that expect
    // a concrete path (and open it themselves) still behave as before.
    return resourceRootList.front() + "/" + resource;
}

std::vector<std::string> StringTranslate::resourceSearchDirs(const std::string& subdir)
{
    std::vector<std::string> dirs;
    std::error_code ec;
    for (const std::string& root : resourceRootList)
    {
        const std::string candidate = root + "/" + subdir;
        if (std::filesystem::is_directory(candidate, ec) && !ec)
        {
            dirs.push_back(candidate);
        }
    }
    return dirs;
}

namespace
{

void loadJsonStringMap(const std::string& path, std::map<std::string, std::string>& table)
{
    std::string contents;
    if (!readTextFile(path, contents))
    {
        throw std::runtime_error("StringTranslate: IOException loading " + path);
    }
    J_JdomParser jdomparser;
    J_JsonRootNode* root = jdomparser.parse(contents);
    if (root->getType() != EnumJsonNodeType::OBJECT)
    {
        throw std::runtime_error("StringTranslate: " + path + " is not a JSON object");
    }
    for (const auto& entry : root->getFields())
    {
        J_JsonNode* value = entry.second;
        if (value != nullptr && value->getType() == EnumJsonNodeType::STRING)
        {
            table[entry.first] = value->getText();
        }
    }
}

} // namespace

bool StringTranslate::loadJsonStringList(const std::string& path, std::vector<std::string>& list)
{
    std::string contents;
    if (!readTextFile(path, contents))
    {
        return false;
    }
    J_JdomParser jdomparser;
    J_JsonRootNode* root = nullptr;
    try
    {
        root = jdomparser.parse(contents);
    }
    catch (const std::exception& e)
    {
        std::fprintf(stderr, "StringTranslate: cannot parse %s (%s)\n", path.c_str(), e.what());
        return false;
    }
    if (root == nullptr || root->getType() != EnumJsonNodeType::ARRAY)
    {
        std::fprintf(stderr, "StringTranslate: %s is not a JSON array\n", path.c_str());
        return false;
    }
    list.clear();
    for (J_JsonNode* node : root->getElements())
    {
        if (node != nullptr && node->getType() == EnumJsonNodeType::STRING)
        {
            list.push_back(node->getText());
        }
    }
    return true;
}

void StringTranslate::func_44021_d()
{
    std::map<std::string, std::string> treemap;
    try
    {
        loadJsonStringMap(resourcePath("lang/languages.json"), treemap);
    }
    catch (const std::exception& e)
    {
        // The log macro is empty in release builds, so keep the variable referenced.
        (void)e;
        REV11_LOG_DEBUG("StringTranslate: IOException loading /lang/languages.json (%s)\n", e.what());
        return;
    }
    field_44027_c = treemap;
}

const std::map<std::string, std::string>& StringTranslate::func_44022_b()
{
    return field_44027_c;
}

void StringTranslate::func_44025_a(std::map<std::string, std::string>& table, const std::string& lang)
{
    const std::string path = resourcePath("lang/" + lang + ".json");
    std::map<std::string, std::string> loaded;
    loadJsonStringMap(path, loaded);
    for (const auto& entry : loaded)
    {
        table[entry.first] = entry.second;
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

std::string StringTranslate::formatString(const std::string& format, const std::vector<std::string>& args)
{
    std::string result;
    result.reserve(format.size());
    std::size_t nextArgument = 0;
    for (std::size_t i = 0; i < format.size(); ++i)
    {
        const char c = format[i];
        if (c != '%')
        {
            result.push_back(c);
            continue;
        }
        if (i + 1 >= format.size())
        {
            result.push_back('%');
            break;
        }
        char conversion = format[++i];
        if (conversion == '%')
        {
            result.push_back('%');
            continue;
        }
        std::size_t argumentIndex = 0;
        bool positional = false;
        std::size_t j = i;
        while (j < format.size() && format[j] >= '0' && format[j] <= '9')
        {
            argumentIndex = argumentIndex * 10 + static_cast<std::size_t>(format[j] - '0');
            ++j;
        }
        std::size_t width = 0;
        bool zeroPad = false;
        if (j < format.size() && format[j] == '$')
        {
            // Positional form: %N<flags/width><conversion>
            positional = true;
            i = j + 1;
            if (i >= format.size())
            {
                result.push_back('%');
                break;
            }
            if (format[i] == '0')
            {
                zeroPad = true;
                ++i;
            }
            while (i < format.size() && format[i] >= '0' && format[i] <= '9')
            {
                width = width * 10 + static_cast<std::size_t>(format[i] - '0');
                ++i;
            }
            if (i >= format.size())
            {
                result.push_back('%');
                break;
            }
            conversion = format[i];
        }
        else
        {
            // Optional '0' flag and width for the ordinary form (%05d).
            if (conversion == '0')
            {
                zeroPad = true;
                if (i + 1 >= format.size())
                {
                    result.push_back('%');
                    result.push_back(conversion);
                    break;
                }
                conversion = format[++i];
            }
            while (i + 1 < format.size() && format[i] >= '0' && format[i] <= '9')
            {
                width = width * 10 + static_cast<std::size_t>(format[i] - '0');
                ++i;
                conversion = format[i];
            }
        }
        if (conversion == 's')
        {
            const std::size_t argIndex = positional ? argumentIndex - 1 : nextArgument++;
            std::string value = argIndex < args.size() ? args[argIndex] : std::string();
            while (value.size() < width)
            {
                value.insert(value.begin(), zeroPad ? '0' : ' ');
            }
            result += value;
        }
        else if (conversion == 'd' || conversion == 'x' || conversion == 'X' || conversion == 'o')
        {
            const std::size_t argIndex = positional ? argumentIndex - 1 : nextArgument++;
            long long value = 0;
            if (argIndex < args.size())
            {
                try
                {
                    std::size_t consumed = 0;
                    value = std::stoll(args[argIndex], &consumed);
                    // Java parses numeric format args from boxed integers; a
                    // non-numeric substitute renders as the raw string.
                    if (consumed == 0)
                    {
                        result += args[argIndex];
                        continue;
                    }
                }
                catch (const std::exception&)
                {
                    result += args[argIndex];
                    continue;
                }
            }
            char buffer[32];
            if (conversion == 'd')
            {
                std::snprintf(buffer, sizeof(buffer), "%lld", value);
            }
            else if (conversion == 'x')
            {
                std::snprintf(buffer, sizeof(buffer), "%llx", value);
            }
            else if (conversion == 'X')
            {
                std::snprintf(buffer, sizeof(buffer), "%llX", value);
            }
            else
            {
                std::snprintf(buffer, sizeof(buffer), "%llo", value);
            }
            std::string number(buffer);
            while (number.size() < width)
            {
                number.insert(number.begin(), zeroPad ? '0' : ' ');
            }
            result += number;
        }
        else if (conversion == 'f')
        {
            const std::size_t argIndex = positional ? argumentIndex - 1 : nextArgument++;
            double value = 0.0;
            if (argIndex < args.size())
            {
                try
                {
                    std::size_t consumed = 0;
                    value = std::stod(args[argIndex], &consumed);
                    if (consumed == 0)
                    {
                        result += args[argIndex];
                        continue;
                    }
                }
                catch (const std::exception&)
                {
                    result += args[argIndex];
                    continue;
                }
            }
            int precision = 6;
            // A leading '.N' precision was already consumed as width digits
            // above (e.g. %.2f parses as precision=2).
            if (width > 0)
            {
                precision = static_cast<int>(width);
            }
            char buffer[64];
            std::snprintf(buffer, sizeof(buffer), "%.*f", precision, value);
            result += buffer;
        }
        else if (conversion == '.')
        {
            // Explicit precision form: %.Nf / %.Ns
            std::size_t precision = 0;
            std::size_t k = i + 1;
            while (k < format.size() && format[k] >= '0' && format[k] <= '9')
            {
                precision = precision * 10 + static_cast<std::size_t>(format[k] - '0');
                ++k;
            }
            if (k >= format.size())
            {
                result.push_back('%');
                break;
            }
            const char precisionConversion = format[k];
            i = k;
            const std::size_t argIndex = positional ? argumentIndex - 1 : nextArgument++;
            if (precisionConversion == 'f')
            {
                double value = 0.0;
                if (argIndex < args.size())
                {
                    try
                    {
                        std::size_t consumed = 0;
                        value = std::stod(args[argIndex], &consumed);
                        if (consumed == 0)
                        {
                            result += args[argIndex];
                            continue;
                        }
                    }
                    catch (const std::exception&)
                    {
                        result += args[argIndex];
                        continue;
                    }
                }
                char buffer[64];
                std::snprintf(buffer, sizeof(buffer), "%.*f", static_cast<int>(precision), value);
                result += buffer;
            }
            else if (precisionConversion == 's')
            {
                std::string value = argIndex < args.size() ? args[argIndex] : std::string();
                if (value.size() > precision)
                {
                    value = value.substr(0, precision);
                }
                result += value;
            }
            else
            {
                // Unsupported conversion: render literally like Java's missing
                // argument handling would not, but keeps older keys stable.
                result.push_back('%');
                result.push_back(precisionConversion);
            }
        }
        else
        {
            // Unknown conversion: keep it visible for debugging.
            result.push_back('%');
            result.push_back(conversion);
        }
    }
    return result;
}

std::string StringTranslate::translateKey(const std::string& s)
{
    return getProperty(translateTable, s, s);
}

std::string StringTranslate::translateKeyFormat(const std::string& s, const std::vector<std::string>& aobj)
{
    const std::string s1 = getProperty(translateTable, s, s);
    return formatString(s1, aobj);
}

std::string StringTranslate::translateNamedKey(const std::string& s)
{
    return getProperty(translateTable, s + ".name", "");
}

bool StringTranslate::canTranslateKey(const std::string& s)
{
    return translateTable.find(s) != translateTable.end();
}

bool StringTranslate::func_46109_d(const std::string& s)
{
    return s == "ar_SA" || s == "he_IL";
}

} // namespace RevisionEngine
