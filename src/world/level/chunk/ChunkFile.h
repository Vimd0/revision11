#pragma once

#include <cstddef>
#include <exception>
#include <filesystem>
#include <regex>
#include <string>

#include "world/level/chunk/ChunkFilePattern.h"

namespace RevisionEngine
{

// A chunk file and the coordinates parsed from its name.
class ChunkFile
{
public:
    const std::filesystem::path chunkFile;
    const int xChunk;
    const int yChunk;

    // Chunk X and Y coordinates parsed from a file name.
    struct ChunkCoords
    {
        int x;
        int y;
    };

    static int characterDigit(char c)
    {
        if (c >= '0' && c <= '9')
        {
            return c - '0';
        }
        if (c >= 'a' && c <= 'z')
        {
            return c - 'a' + 10;
        }
        if (c >= 'A' && c <= 'Z')
        {
            return c - 'A' + 10;
        }
        return -1;
    }

    static int parseIntBase36(const std::string& s)
    {
        int result = 0;
        bool negative = false;
        size_t i = 0;
        const size_t len = s.size();
        int limit = -2147483647;
        if (len > 0)
        {
            const char firstChar = s[0];
            if (firstChar < '0')
            {
                if (firstChar == '-')
                {
                    negative = true;
                    limit = -2147483647 - 1;
                }
                else if (firstChar != '+')
                {
                    throw std::exception();
                }
                if (len == 1)
                {
                    throw std::exception();
                }
                i++;
            }
            const int multmin = limit / 36;
            while (i < len)
            {
                const int digit = characterDigit(s[i++]);
                if (digit < 0)
                {
                    throw std::exception();
                }
                if (result < multmin)
                {
                    throw std::exception();
                }
                result *= 36;
                if (result < limit + digit)
                {
                    throw std::exception();
                }
                result -= digit;
            }
        }
        else
        {
            throw std::exception();
        }
        return negative ? result : -result;
    }

    static ChunkCoords computeCoords(const std::filesystem::path& file)
    {
        std::smatch matcher;
        const std::string filename = file.filename().string();
        if (std::regex_match(filename, matcher, ChunkFilePattern::dataFilenamePattern))
        {
            ChunkCoords coords;
            coords.x = parseIntBase36(matcher[1].str());
            coords.y = parseIntBase36(matcher[2].str());
            return coords;
        }
        else
        {
            ChunkCoords coords;
            coords.x = 0;
            coords.y = 0;
            return coords;
        }
    }

    ChunkFile(const std::filesystem::path& file) : ChunkFile(file, computeCoords(file))
    {
    }

    ChunkFile(const std::filesystem::path& file, const ChunkCoords& coords) : chunkFile(file), xChunk(coords.x), yChunk(coords.y)
    {
    }

    int compareChunks(const ChunkFile& chunkfile) const
    {
        int i = xChunk >> 5;
        int j = chunkfile.xChunk >> 5;
        if (i == j)
        {
            int k = yChunk >> 5;
            int l = chunkfile.yChunk >> 5;
            return k - l;
        }
        else
        {
            return i - j;
        }
    }

    std::filesystem::path getChunkFile() const
    {
        return chunkFile;
    }

    int getXChunk() const
    {
        return xChunk;
    }

    int getYChunk() const
    {
        return yChunk;
    }
};

} // namespace RevisionEngine
