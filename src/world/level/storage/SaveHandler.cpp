#include "world/level/storage/SaveHandler.h"

#include "nbt/CompressedStreamTools.h"
#include "platform/AppPlatform.h"
#include "nbt/NBTTagCompound.h"
#include "world/level/chunk/storage/ChunkLoader.h"
#include "world/level/WorldInfo.h"
#include "world/level/dimension/WorldProvider.h"

#include <chrono>
#include <cstdio>
#include <fstream>
#include <stdexcept>

namespace RevisionEngine
{

namespace
{

std::int64_t currentTimeMillis()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

} // namespace

SaveHandler::SaveHandler(const std::filesystem::path& file, const std::string& s, bool flag) : now(currentTimeMillis()), saveDirectoryName(s)
{
    saveDirectory = file / s;
    std::filesystem::create_directories(saveDirectory);
    playersDirectory = saveDirectory / "players";
    mapDataDir = saveDirectory / "data";
    std::filesystem::create_directories(mapDataDir);
    if (flag)
    {
        std::filesystem::create_directories(playersDirectory);
    }
    createSessionLock();
}

void SaveHandler::createSessionLock()
{
    std::filesystem::path lockFile = saveDirectory / "session.lock";
    std::ofstream ofs(lockFile, std::ios::binary);
    if (ofs.is_open())
    {
        ofs.write(reinterpret_cast<const char*>(&now), sizeof(now));
        ofs.close();
    }
    else
    {
        RevisionEngine::platform::logMessage("[save] cannot write session.lock in %s\n", saveDirectory.string().c_str());
    }
}

void SaveHandler::checkSessionLock()
{
    std::filesystem::path lockFile = saveDirectory / "session.lock";
    std::int64_t stored = 0;
    {
        std::ifstream ifs(lockFile, std::ios::binary);
        if (!ifs.is_open())
        {
            throw std::runtime_error("Failed to check session lock, aborting");
        }
        ifs.read(reinterpret_cast<char*>(&stored), sizeof(stored));
        ifs.close();
    }

    if (stored != now)
    {
        throw std::runtime_error("The save has been modified by another instance, aborting");
    }
}

IChunkLoader* SaveHandler::getChunkLoader(WorldProvider* worldprovider)
{
    if (worldprovider != nullptr && worldprovider->worldType == -1)
    {
        std::filesystem::path netherDir = saveDirectory / "DIM-1";
        std::filesystem::create_directories(netherDir);
        return new ChunkLoader(netherDir, true);
    }

    if (worldprovider != nullptr && worldprovider->worldType == 1)
    {
        std::filesystem::path endDir = saveDirectory / "DIM1";
        std::filesystem::create_directories(endDir);
        return new ChunkLoader(endDir, true);
    }

    return new ChunkLoader(saveDirectory, true);
}

RevisionEngine::nbt::NBTTagCompound* SaveHandler::readLevelDataTag(const std::filesystem::path& levelDat)
{
    std::filesystem::path levelDatOld = saveDirectory / "level.dat_old";

    if (std::filesystem::exists(levelDat))
    {
        std::ifstream ifs(levelDat, std::ios::binary);
        if (ifs.is_open())
        {
            RevisionEngine::nbt::NBTTagCompound* tag =
                RevisionEngine::nbt::CompressedStreamTools::loadGzippedCompoundFromInputStream(ifs);
            if (tag != nullptr)
            {
                return tag;
            }
        }
    }

    if (std::filesystem::exists(levelDatOld))
    {
        std::ifstream ifs(levelDatOld, std::ios::binary);
        if (ifs.is_open())
        {
            return RevisionEngine::nbt::CompressedStreamTools::loadGzippedCompoundFromInputStream(ifs);
        }
    }

    return nullptr;
}

WorldInfo* SaveHandler::loadWorldInfo()
{
    std::filesystem::path levelDat = saveDirectory / "level.dat";
    RevisionEngine::nbt::NBTTagCompound* tag = readLevelDataTag(levelDat);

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
    return info;
}

void SaveHandler::saveWorldInfoAndPlayer(WorldInfo* worldinfo, const std::vector<EntityPlayer*>& list)
{
    worldinfo->setSaveVersion(19133);
    RevisionEngine::nbt::NBTTagCompound* tag = worldinfo->getNBTTagCompoundWithPlayer(list);
    RevisionEngine::nbt::NBTTagCompound* root = new RevisionEngine::nbt::NBTTagCompound();
    root->setCompoundTag("Data", tag);

    std::filesystem::path levelDatNew = saveDirectory / "level.dat_new";
    std::filesystem::path levelDat = saveDirectory / "level.dat";
    std::filesystem::path levelDatOld = saveDirectory / "level.dat_old";

    try
    {
        if (std::filesystem::exists(levelDat))
        {
            if (std::filesystem::exists(levelDatOld))
            {
                std::filesystem::remove(levelDatOld);
            }
            std::filesystem::rename(levelDat, levelDatOld);
        }

        {
            std::ofstream ofs(levelDatNew, std::ios::binary);
            if (ofs.is_open())
            {
                RevisionEngine::nbt::CompressedStreamTools::writeGzippedCompoundToOutputStream(*root, ofs);
                ofs.close();
            }
        }

        if (std::filesystem::exists(levelDat))
        {
            std::filesystem::remove(levelDat);
        }
        std::filesystem::rename(levelDatNew, levelDat);
    }
    catch (const std::exception& e)
    {
        std::printf("Failed to save world info and player data: %s\n", e.what());
    }

    delete root;
}

void SaveHandler::saveWorldInfo(WorldInfo* worldinfo)
{
    // Same stamp as saveWorldInfoAndPlayer (Java AnvilSaveHandler parity).
    worldinfo->setSaveVersion(19133);
    RevisionEngine::nbt::NBTTagCompound* tag = worldinfo->getNBTTagCompound();
    RevisionEngine::nbt::NBTTagCompound* root = new RevisionEngine::nbt::NBTTagCompound();
    root->setCompoundTag("Data", tag);

    std::filesystem::path levelDatNew = saveDirectory / "level.dat_new";
    std::filesystem::path levelDat = saveDirectory / "level.dat";
    std::filesystem::path levelDatOld = saveDirectory / "level.dat_old";

    try
    {
        if (std::filesystem::exists(levelDat))
        {
            if (std::filesystem::exists(levelDatOld))
            {
                std::filesystem::remove(levelDatOld);
            }
            std::filesystem::rename(levelDat, levelDatOld);
        }

        {
            std::ofstream ofs(levelDatNew, std::ios::binary);
            if (ofs.is_open())
            {
                RevisionEngine::nbt::CompressedStreamTools::writeGzippedCompoundToOutputStream(*root, ofs);
                ofs.close();
            }
        }

        if (std::filesystem::exists(levelDat))
        {
            std::filesystem::remove(levelDat);
        }
        std::filesystem::rename(levelDatNew, levelDat);
    }
    catch (const std::exception& e)
    {
        std::printf("Failed to save world info: %s\n", e.what());
    }

    delete root;
}

std::filesystem::path SaveHandler::getMapFile(const std::string& s)
{
    return mapDataDir / (s + ".dat");
}

std::string SaveHandler::getSaveDirectoryName()
{
    return saveDirectoryName;
}

} // namespace RevisionEngine
