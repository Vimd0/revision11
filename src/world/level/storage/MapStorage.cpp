#include "world/level/storage/MapStorage.h"

#include "nbt/CompressedStreamTools.h"
#include "nbt/NBTBase.h"
#include "nbt/NBTTagCompound.h"
#include "nbt/NBTTagShort.h"
#include "world/level/storage/ISaveHandler.h"
#include "client/map/MapData.h"
#include "world/level/storage/WorldSavedData.h"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace RevisionEngine
{

MapStorage::MapStorage(ISaveHandler* isavehandler) : saveHandler(isavehandler)
{
    loadIdCounts();
}

WorldSavedData* MapStorage::loadData(const char* classTag, const std::string& s)
{
    std::string dataClass(classTag != nullptr ? classTag : "");
    WorldSavedData* worldsaveddata = nullptr;
    std::map<std::string, WorldSavedData*>::const_iterator it = loadedDataMap.find(s);
    if (it != loadedDataMap.end())
    {
        return it->second;
    }
    if (saveHandler != nullptr)
    {
        try
        {
            std::filesystem::path file = saveHandler->getMapFile(s);
            if (std::filesystem::exists(file))
            {
                std::ifstream ifs(file, std::ios::binary);
                if (ifs.is_open())
                {
                    RevisionEngine::nbt::NBTTagCompound* nbttagcompound =
                        RevisionEngine::nbt::CompressedStreamTools::loadGzippedCompoundFromInputStream(ifs);
                    ifs.close();
                    if (nbttagcompound != nullptr && nbttagcompound->hasKey("data"))
                    {
                        if (dataClass == "MapData")
                        {
                            worldsaveddata = new MapData(s);
                        }
                        if (worldsaveddata != nullptr)
                        {
                            worldsaveddata->readFromNBT(nbttagcompound->getCompoundTag("data"));
                        }
                    }
                }
            }
        }
        catch (const std::exception& e)
        {
            std::printf("MapStorage::loadData failed for '%s': %s\n", s.c_str(), e.what());
        }
    }
    if (worldsaveddata != nullptr)
    {
        loadedDataMap[s] = worldsaveddata;
        loadedDataList.push_back(worldsaveddata);
    }
    return worldsaveddata;
}

void MapStorage::setData(const std::string& s, WorldSavedData* worldsaveddata)
{
    if (worldsaveddata == nullptr)
    {
        throw std::runtime_error("Can't set null data");
    }
    std::map<std::string, WorldSavedData*>::iterator it = loadedDataMap.find(s);
    if (it != loadedDataMap.end())
    {
        auto listIt = std::find(loadedDataList.begin(), loadedDataList.end(), it->second);
        if (listIt != loadedDataList.end())
        {
            loadedDataList.erase(listIt);
        }
        loadedDataMap.erase(it);
    }
    loadedDataMap[s] = worldsaveddata;
    loadedDataList.push_back(worldsaveddata);
}

void MapStorage::saveAllData()
{
    for (int i = 0; i < static_cast<int>(loadedDataList.size()); i++)
    {
        WorldSavedData* worldsaveddata = loadedDataList[i];
        if (worldsaveddata->isDirty())
        {
            saveData(worldsaveddata);
            worldsaveddata->setDirty(false);
        }
    }
}

void MapStorage::saveData(WorldSavedData* worldsaveddata)
{
    if (saveHandler == nullptr)
    {
        return;
    }
    try
    {
        std::filesystem::path file = saveHandler->getMapFile(worldsaveddata->mapName);
        if (!file.empty())
        {
            RevisionEngine::nbt::NBTTagCompound* nbttagcompound = new RevisionEngine::nbt::NBTTagCompound();
            worldsaveddata->writeToNBT(nbttagcompound);
            RevisionEngine::nbt::NBTTagCompound* root = new RevisionEngine::nbt::NBTTagCompound();
            root->setCompoundTag("data", nbttagcompound);
            std::ofstream ofs(file, std::ios::binary);
            if (ofs.is_open())
            {
                RevisionEngine::nbt::CompressedStreamTools::writeGzippedCompoundToOutputStream(*root, ofs);
                ofs.close();
            }
            delete root;
        }
    }
    catch (const std::exception& e)
    {
        std::printf("MapStorage::saveData failed for '%s': %s\n", worldsaveddata->mapName.c_str(), e.what());
    }
}

void MapStorage::loadIdCounts()
{
    try
    {
        idCounts.clear();
        if (saveHandler == nullptr)
        {
            return;
        }
        std::filesystem::path file = saveHandler->getMapFile("idcounts");
        if (std::filesystem::exists(file))
        {
            std::ifstream ifs(file, std::ios::binary);
            if (ifs.is_open())
            {
                RevisionEngine::nbt::NBTTagCompound* nbttagcompound =
                    RevisionEngine::nbt::CompressedStreamTools::read(ifs);
                ifs.close();
                if (nbttagcompound != nullptr)
                {
                    std::vector<RevisionEngine::nbt::NBTBase*> tags = nbttagcompound->getTags();
                    for (std::size_t i = 0; i < tags.size(); i++)
                    {
                        RevisionEngine::nbt::NBTBase* nbtbase = tags[i];
                        if (nbtbase->getType() == 2)
                        {
                            RevisionEngine::nbt::NBTTagShort* tagshort =
                                static_cast<RevisionEngine::nbt::NBTTagShort*>(nbtbase);
                            idCounts[tagshort->getKey()] = tagshort->shortValue;
                        }
                    }
                }
            }
        }
    }
    catch (const std::exception& e)
    {
        std::printf("MapStorage::loadIdCounts failed: %s\n", e.what());
    }
}

int MapStorage::getUniqueDataId(const std::string& s)
{
    std::map<std::string, std::int16_t>::iterator it = idCounts.find(s);
    std::int16_t short1;
    if (it == idCounts.end())
    {
        short1 = 0;
    }
    else
    {
        short1 = static_cast<std::int16_t>(it->second + 1);
    }
    idCounts[s] = short1;
    if (saveHandler == nullptr)
    {
        return short1;
    }
    try
    {
        std::filesystem::path file = saveHandler->getMapFile("idcounts");
        if (!file.empty())
        {
            RevisionEngine::nbt::NBTTagCompound* nbttagcompound = new RevisionEngine::nbt::NBTTagCompound();
            for (std::map<std::string, std::int16_t>::iterator iter = idCounts.begin(); iter != idCounts.end(); ++iter)
            {
                nbttagcompound->setShort(iter->first, iter->second);
            }
            std::ofstream ofs(file, std::ios::binary);
            if (ofs.is_open())
            {
                RevisionEngine::nbt::CompressedStreamTools::writeTo(*nbttagcompound, ofs);
                ofs.close();
            }
            delete nbttagcompound;
        }
    }
    catch (const std::exception& e)
    {
        std::printf("MapStorage::getUniqueDataId failed: %s\n", e.what());
    }
    return short1;
}

} // namespace RevisionEngine
