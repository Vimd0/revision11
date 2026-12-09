#pragma once

#include <string>

namespace RevisionEngine
{

enum class EnumWorldFeature
{
    DEFAULT,
    BETA,
    POCKET,
    Count
};

inline const char* enumWorldFeatureName(EnumWorldFeature feature)
{
    switch (feature)
    {
        case EnumWorldFeature::BETA:
            return "beta";
        case EnumWorldFeature::POCKET:
            return "pocket";
        case EnumWorldFeature::DEFAULT:
        case EnumWorldFeature::Count:
            break;
    }
    return "default";
}

inline EnumWorldFeature enumWorldFeatureFromName(const std::string& name)
{
    if (name == "beta")
    {
        return EnumWorldFeature::BETA;
    }
    if (name == "pocket")
    {
        return EnumWorldFeature::POCKET;
    }
    return EnumWorldFeature::DEFAULT;
}

} // namespace RevisionEngine