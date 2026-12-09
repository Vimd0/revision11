#include "world/level/chunk/storage/RegionFileCache.h"

#include <ios>
#include <stdexcept>

#include "world/level/chunk/storage/RegionFile.h"

namespace RevisionEngine
{

std::unordered_map<std::filesystem::path, RegionFile*> RegionFileCache::regionsByFilename;
std::recursive_mutex RegionFileCache::cacheMutex;

RegionFile* RegionFileCache::createOrLoadRegionFile(const std::filesystem::path& file, int i, int j)
{
    std::lock_guard<std::recursive_mutex> lock(cacheMutex);
    std::filesystem::path file1 = file / "region";
    std::filesystem::path file2 = file1 / ("r." + std::to_string(i >> 5) + "." + std::to_string(j >> 5) + ".mcr");
    auto it = regionsByFilename.find(file2);
    if (it != regionsByFilename.end())
    {
        RegionFile* regionfile = it->second;
        if (regionfile != nullptr)
        {
            return regionfile;
        }
    }
    std::error_code ec;
    if (!std::filesystem::exists(file1, ec))
    {
        std::filesystem::create_directories(file1, ec);
    }
    if (regionsByFilename.size() >= 256)
    {
        clearRegionFileReferences();
    }
    RegionFile* regionfile1 = new RegionFile(file2);
    regionsByFilename[file2] = regionfile1;
    return regionfile1;
}

void RegionFileCache::clearRegionFileReferences()
{
    std::lock_guard<std::recursive_mutex> lock(cacheMutex);
    for (auto& pair : regionsByFilename)
    {
        RegionFile* regionfile = pair.second;
        if (regionfile != nullptr)
        {
            try
            {
                regionfile->close();
            }
            catch (const std::ios_base::failure&)
            {
            }
            delete regionfile;
        }
    }
    regionsByFilename.clear();
}

std::istream* RegionFileCache::getChunkInputStream(const std::filesystem::path& file, int i, int j)
{
    std::lock_guard<std::recursive_mutex> lock(cacheMutex);
    RegionFile* regionfile = createOrLoadRegionFile(file, i, j);
    std::istream* stream = regionfile->getChunkDataInputStream(i & 0x1f, j & 0x1f);
    return stream;
}

ChunkDataOutputStream* RegionFileCache::getChunkOutputStream(const std::filesystem::path& file, int i, int j)
{
    std::lock_guard<std::recursive_mutex> lock(cacheMutex);
    RegionFile* regionfile = createOrLoadRegionFile(file, i, j);
    ChunkDataOutputStream* stream = regionfile->getChunkDataOutputStream(i & 0x1f, j & 0x1f);
    return stream;
}

} // namespace RevisionEngine
