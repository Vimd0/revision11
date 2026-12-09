#include "world/level/storage/SaveFormatOld.h"

#include "nbt/CompressedStreamTools.h"
#include "nbt/NBTTagCompound.h"
#include "client/gui/IProgressUpdate.h"
#include "world/level/storage/SaveFormatComparator.h"
#include "world/level/storage/SaveHandler.h"
#include "world/level/WorldInfo.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace RevisionEngine
{

namespace
{

void removeDirectoryRecursive(const std::filesystem::path& dir)
{
    if (!std::filesystem::exists(dir))
    {
        return;
    }
    std::error_code ec;
    for (const auto& entry : std::filesystem::recursive_directory_iterator(dir, std::filesystem::directory_options::skip_permission_denied, ec))
    {
        if (entry.is_regular_file() || entry.is_symlink())
        {
            std::filesystem::remove(entry.path(), ec);
        }
    }
    std::filesystem::remove_all(dir, ec);
}

} // namespace

SaveFormatOld::SaveFormatOld(const std::filesystem::path& file)
{
    savesDirectory = file;
    if (!std::filesystem::exists(savesDirectory))
    {
        std::filesystem::create_directories(savesDirectory);
    }
}

std::string SaveFormatOld::getFormatName()
{
    return "Old Format";
}

std::vector<SaveFormatComparator*> SaveFormatOld::getSaveList()
{
    std::vector<SaveFormatComparator*> list;
    for (int i = 1; i <= 5; i++)
    {
        std::string name = "World" + std::to_string(i);
        WorldInfo* info = getWorldInfo(name);
        if (info != nullptr)
        {
            list.push_back(new SaveFormatComparator(
                name,
                info->getWorldName(),
                info->getLastTimePlayed(),
                info->getSizeOnDisk(),
                info->getGameType(),
                false,
                info->isHardcoreModeEnabled(),
                info->areCommandsAllowed()
            ));
            delete info;
        }
    }
    return list;
}

WorldInfo* SaveFormatOld::readLevelData(const std::filesystem::path& worldDir)
{
    std::filesystem::path levelDat = worldDir / "level.dat";
    std::filesystem::path levelDatOld = worldDir / "level.dat_old";

    RevisionEngine::nbt::NBTTagCompound* tag = nullptr;

    if (std::filesystem::exists(levelDat))
    {
        std::ifstream ifs(levelDat, std::ios::binary);
        if (ifs.is_open())
        {
            tag = RevisionEngine::nbt::CompressedStreamTools::loadGzippedCompoundFromInputStream(ifs);
        }
    }

    if (tag == nullptr && std::filesystem::exists(levelDatOld))
    {
        std::ifstream ifs(levelDatOld, std::ios::binary);
        if (ifs.is_open())
        {
            tag = RevisionEngine::nbt::CompressedStreamTools::loadGzippedCompoundFromInputStream(ifs);
        }
    }

    if (tag == nullptr)
    {
        return nullptr;
    }

    RevisionEngine::nbt::NBTTagCompound* dataTag = tag;
    if (tag->hasKey("Data"))
    {
        dataTag = tag->getCompoundTag("Data");
    }

    WorldInfo* info = new WorldInfo(dataTag);
    delete tag;
    return info;
}

void SaveFormatOld::flushCache()
{
}

WorldInfo* SaveFormatOld::getWorldInfo(const std::string& s)
{
    std::filesystem::path worldDir = savesDirectory / s;
    return readLevelData(worldDir);
}

ISaveHandler* SaveFormatOld::getSaveLoader(const std::string& s, bool flag)
{
    return new SaveHandler(savesDirectory, s, flag);
}

bool SaveFormatOld::isOldMapFormat(const std::string& s)
{
    WorldInfo* info = getWorldInfo(s);
    if (info == nullptr)
    {
        return false;
    }
    int version = info->getSaveVersion();
    delete info;
    return version == 19132;
}

bool SaveFormatOld::convertMapFormat(const std::string&, IProgressUpdate*)
{
    return false;
}

void SaveFormatOld::renameWorld(const std::string& s, const std::string& s1)
{
    std::filesystem::path worldDir = savesDirectory / s;
    std::filesystem::path levelDat = worldDir / "level.dat";

    if (!std::filesystem::exists(levelDat))
    {
        return;
    }

    RevisionEngine::nbt::NBTTagCompound* tag = nullptr;
    {
        std::ifstream ifs(levelDat, std::ios::binary);
        if (ifs.is_open())
        {
            tag = RevisionEngine::nbt::CompressedStreamTools::loadGzippedCompoundFromInputStream(ifs);
        }
    }

    if (tag == nullptr)
    {
        return;
    }

    RevisionEngine::nbt::NBTTagCompound* dataTag = tag;
    if (tag->hasKey("Data"))
    {
        dataTag = tag->getCompoundTag("Data");
    }

    dataTag->setString("LevelName", s1);

    {
        std::ofstream ofs(levelDat, std::ios::binary);
        if (ofs.is_open())
        {
            RevisionEngine::nbt::CompressedStreamTools::writeGzippedCompoundToOutputStream(*tag, ofs);
        }
    }

    delete tag;
}

void SaveFormatOld::deleteWorldDirectory(const std::string& s)
{
    std::filesystem::path worldDir = savesDirectory / s;
    removeDirectoryRecursive(worldDir);
}

} // namespace RevisionEngine
