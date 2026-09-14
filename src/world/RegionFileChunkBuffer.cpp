#include "world/RegionFileChunkBuffer.h"

#include "world/RegionFile.h"

namespace RevisionEngine
{

RegionFileChunkBuffer::RegionFileChunkBuffer(RegionFile* regionfile, int i, int j) : regionFile(regionfile), chunkX(i), chunkZ(j)
{
    buf.reserve(8096);
}

void RegionFileChunkBuffer::write(const std::uint8_t* data, std::size_t n)
{
    buf.insert(buf.end(), data, data + n);
}

void RegionFileChunkBuffer::close()
{
    regionFile->write(chunkX, chunkZ, buf.data(), static_cast<int>(buf.size()));
}

} // namespace RevisionEngine
