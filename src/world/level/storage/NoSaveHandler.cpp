#include "world/level/storage/NoSaveHandler.h"

#include <filesystem>

namespace RevisionEngine
{

WorldInfo* NoSaveHandler::loadWorldInfo()
{
    return nullptr;
}

void NoSaveHandler::checkSessionLock()
{
}

IChunkLoader* NoSaveHandler::getChunkLoader(WorldProvider*)
{
    return nullptr;
}

void NoSaveHandler::saveWorldInfoAndPlayer(WorldInfo*, const std::vector<EntityPlayer*>&)
{
}

void NoSaveHandler::saveWorldInfo(WorldInfo*)
{
}

std::filesystem::path NoSaveHandler::getMapFile(const std::string& s)
{
    return std::filesystem::path() / s;
}

std::string NoSaveHandler::getSaveDirectoryName()
{
    return "TestWorld";
}

} // namespace RevisionEngine
