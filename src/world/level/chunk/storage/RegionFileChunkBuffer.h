#pragma once

#include <cstdint>
#include <vector>

namespace RevisionEngine
{

class RegionFile;

class RegionFileChunkBuffer
{
public:
    RegionFile* regionFile;
    int chunkX;
    int chunkZ;
    std::vector<std::uint8_t> buf;

    RegionFileChunkBuffer(RegionFile* regionfile, int i, int j);
    void write(const std::uint8_t* data, std::size_t n);
    void close();
};

} // namespace RevisionEngine
