#pragma once

namespace RevisionEngine
{

enum class EnumOS2
{
    linux,
    solaris,
    windows,
    macos,
    unknown,
    Count
};

inline const char* enumOS2Name(EnumOS2 os)
{
    switch (os)
    {
        case EnumOS2::linux:
            return "linux";
        case EnumOS2::solaris:
            return "solaris";
        case EnumOS2::windows:
            return "windows";
        case EnumOS2::macos:
            return "macos";
        case EnumOS2::unknown:
            return "unknown";
        case EnumOS2::Count:
            break;
    }
    return "";
}

} // namespace RevisionEngine
