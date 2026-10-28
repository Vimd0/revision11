#pragma once

#include <string>

namespace RevisionEngine
{

// Console worlds are the classic 864x864 block map (54 chunks).
// Nether is scaled down by the console hell scale. 
// Pocket worlds use the landed map size of 256x256 blocks (16 chunks).
enum class EnumWorldSize
{
    INFINITE,
    CONSOLE,
    POCKET,
    Count
};

constexpr int CONSOLE_WORLD_CHUNKS = 54; // 864 blocks
constexpr int CONSOLE_HELL_SCALE = 3; // 1 nether block = 3 overworld blocks
constexpr int CONSOLE_HELL_CHUNKS = CONSOLE_WORLD_CHUNKS / CONSOLE_HELL_SCALE; // 18 chunks / 288 blocks
constexpr int POCKET_WORLD_CHUNKS = 16; // 256 blocks

inline const char* enumWorldSizeName(EnumWorldSize size)
{
    switch (size)
    {
        case EnumWorldSize::INFINITE:
            return "INFINITE";
        case EnumWorldSize::CONSOLE:
            return "CONSOLE";
        case EnumWorldSize::POCKET:
            return "POCKET";
        case EnumWorldSize::Count:
            break;
    }
    return "INFINITE";
}

inline EnumWorldSize worldSizeFromName(const std::string& s)
{
    if (s == "CONSOLE")
    {
        return EnumWorldSize::CONSOLE;
    }
    if (s == "POCKET")
    {
        return EnumWorldSize::POCKET;
    }
    return EnumWorldSize::INFINITE;
}

inline std::string enumWorldSizeLangName(EnumWorldSize size)
{
    switch (size)
    {
        case EnumWorldSize::CONSOLE:
            return "console";
        case EnumWorldSize::POCKET:
            return "pocket";
        case EnumWorldSize::INFINITE:
        case EnumWorldSize::Count:
            break;
    }
    return "infinite";
}

inline std::string func_46137_a(EnumWorldSize size)
{
    return "selectWorld.worldSize." + enumWorldSizeLangName(size);
}

inline bool enumWorldSizeIsFinite(EnumWorldSize size)
{
    return size == EnumWorldSize::CONSOLE || size == EnumWorldSize::POCKET;
}

// Console maps are centred on the origin, while the
// pocket edition map runs from 0 up to its side length.
inline int enumWorldSizeMinBlock(EnumWorldSize size, int blocks)
{
    if (size == EnumWorldSize::POCKET)
    {
        return 0;
    }
    return -blocks / 2;
}

inline int enumWorldSizeMaxBlock(EnumWorldSize size, int blocks)
{
    return enumWorldSizeMinBlock(size, blocks) + blocks;
}

inline int enumWorldSizeMinChunk(EnumWorldSize size, int chunks)
{
    if (size == EnumWorldSize::POCKET)
    {
        return 0;
    }
    return -chunks / 2;
}

inline int enumWorldSizeMaxChunk(EnumWorldSize size, int chunks)
{
    return enumWorldSizeMinChunk(size, chunks) + chunks;
}

// Side length of the world in blocks; 0 means unbounded.
inline int enumWorldSizeBlocks(EnumWorldSize size)
{
    switch (size)
    {
        case EnumWorldSize::CONSOLE:
            return CONSOLE_WORLD_CHUNKS * 16;
        case EnumWorldSize::POCKET:
            return POCKET_WORLD_CHUNKS * 16;
        case EnumWorldSize::INFINITE:
        case EnumWorldSize::Count:
            break;
    }
    return 0;
}

// Side length of the Nether in chunks for a given world size (0 = unbounded).
inline int enumWorldSizeHellChunks(EnumWorldSize size)
{
    switch (size)
    {
        case EnumWorldSize::CONSOLE:
            return CONSOLE_HELL_CHUNKS;
        case EnumWorldSize::POCKET:
            return POCKET_WORLD_CHUNKS;
        case EnumWorldSize::INFINITE:
        case EnumWorldSize::Count:
            break;
    }
    return 0;
}

} // namespace RevisionEngine
