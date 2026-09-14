#pragma once

#include <cstddef>
#include <string>

namespace RevisionEngine
{

enum class EnumWorldType
{
    DEFAULT,
    FLAT,
    Count
};

inline const char* enumWorldTypeName(EnumWorldType type)
{
    switch (type)
    {
        case EnumWorldType::DEFAULT:
            return "DEFAULT";
        case EnumWorldType::FLAT:
            return "FLAT";
        case EnumWorldType::Count:
            break;
    }
    return "";
}

inline const char* enumWorldTypeGeneratorName(EnumWorldType type)
{
    switch (type)
    {
        case EnumWorldType::DEFAULT:
            return "default";
        case EnumWorldType::FLAT:
            return "flat";
        case EnumWorldType::Count:
            break;
    }
    return "";
}

inline std::string func_46136_a(EnumWorldType type)
{
    return std::string("generator.") + enumWorldTypeGeneratorName(type);
}

inline const EnumWorldType* func_46135_a(const std::string& s)
{
    static const EnumWorldType values[] = {EnumWorldType::DEFAULT, EnumWorldType::FLAT};
    for (std::size_t j = 0; j < 2; j++)
    {
        if (s == enumWorldTypeName(values[j]))
        {
            return &values[j];
        }
    }
    return nullptr;
}

} // namespace RevisionEngine
