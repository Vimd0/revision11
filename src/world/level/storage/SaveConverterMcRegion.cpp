#include "world/level/storage/SaveConverterMcRegion.h"

#include "world/level/chunk/storage/RegionFileCache.h"
#include "world/level/storage/SaveFormatComparator.h"
#include "world/level/storage/SaveOldDir.h"
#include "world/level/WorldInfo.h"

#include <filesystem>

namespace RevisionEngine
{

SaveConverterMcRegion::SaveConverterMcRegion(const std::filesystem::path& file) : SaveFormatOld(file)
{
}

std::string SaveConverterMcRegion::getFormatName()
{
    return "Scaevolus' McRegion";
}

std::vector<SaveFormatComparator*> SaveConverterMcRegion::getSaveList()
{
    std::vector<SaveFormatComparator*> list;

    if (!std::filesystem::exists(savesDirectory))
    {
        return list;
    }

    std::error_code ec;
    for (const auto& entry : std::filesystem::directory_iterator(savesDirectory, ec))
    {
        if (!entry.is_directory())
        {
            continue;
        }

        std::string dirName = entry.path().filename().string();
        WorldInfo* info = getWorldInfo(dirName);
        if (info != nullptr)
        {
            list.push_back(new SaveFormatComparator(dirName, info->getWorldName(), info->getLastTimePlayed(), info->getSizeOnDisk(), info->getGameType(), false, info->isHardcoreModeEnabled(), info->areCommandsAllowed()));
            delete info;
        }
    }
    return list;
}

ISaveHandler* SaveConverterMcRegion::getSaveLoader(const std::string& s, bool flag)
{
    return new SaveOldDir(savesDirectory, s, flag);
}

bool SaveConverterMcRegion::isOldMapFormat(const std::string& s)
{
    WorldInfo* info = getWorldInfo(s);
    if (info == nullptr)
    {
        return false;
    }
    int version = info->getSaveVersion();
    delete info;
    return version == 0;
}

bool SaveConverterMcRegion::convertMapFormat(const std::string&, IProgressUpdate*)
{
    // deferred: old-world conversion not needed for initial port
    return false;
}

void SaveConverterMcRegion::flushCache()
{
    RegionFileCache::clearRegionFileReferences();
}

} // namespace RevisionEngine
