#pragma once

#include <cstdint>
#include <vector>

namespace RevisionEngine
{

class RegionFile;

// Collects one chunk's compressed bytes before they are written.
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
