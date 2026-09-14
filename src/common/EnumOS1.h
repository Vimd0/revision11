#pragma once

namespace RevisionEngine
{

enum class EnumOS1
{
    linux,
    solaris,
    windows,
    macos,
    unknown,
    Count
};

inline const char* enumOS1Name(EnumOS1 os)
{
    switch (os)
    {
        case EnumOS1::linux:
            return "linux";
        case EnumOS1::solaris:
            return "solaris";
        case EnumOS1::windows:
            return "windows";
        case EnumOS1::macos:
            return "macos";
        case EnumOS1::unknown:
            return "unknown";
        case EnumOS1::Count:
            break;
    }
    return "";
}

} // namespace RevisionEngine
