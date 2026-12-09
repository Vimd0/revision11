#include "world/level/storage/SaveHandlerMP.h"

#include "world/level/WorldInfo.h"

#include <filesystem>

namespace RevisionEngine
{

WorldInfo* SaveHandlerMP::loadWorldInfo()
{
    return nullptr;
}

void SaveHandlerMP::checkSessionLock()
{
}

IChunkLoader* SaveHandlerMP::getChunkLoader(WorldProvider*)
{
    return nullptr;
}

void SaveHandlerMP::saveWorldInfoAndPlayer(WorldInfo*, const std::vector<EntityPlayer*>&)
{
}

void SaveHandlerMP::saveWorldInfo(WorldInfo*)
{
}

std::filesystem::path SaveHandlerMP::getMapFile(const std::string&)
{
    return std::filesystem::path();
}

std::string SaveHandlerMP::getSaveDirectoryName()
{
    return "none";
}

} // namespace RevisionEngine