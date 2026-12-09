#pragma once

#include <filesystem>
#include <istream>
#include <mutex>
#include <string>
#include <unordered_map>

namespace RevisionEngine
{

class RegionFile;
class ChunkDataOutputStream;

// Shared cache of open region files, keyed by path.
class RegionFileCache
{
public:
    static std::unordered_map<std::filesystem::path, RegionFile*> regionsByFilename;
    static std::recursive_mutex cacheMutex;

    RegionFileCache() = delete;

    static RegionFile* createOrLoadRegionFile(const std::filesystem::path& file, int i, int j);
    static void clearRegionFileReferences();
    static std::istream* getChunkInputStream(const std::filesystem::path& file, int i, int j);
    static ChunkDataOutputStream* getChunkOutputStream(const std::filesystem::path& file, int i, int j);
};

} // namespace RevisionEngine
