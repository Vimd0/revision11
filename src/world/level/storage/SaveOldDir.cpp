#include "world/level/storage/SaveOldDir.h"

#include "world/level/chunk/storage/ThreadedChunkLoader.h"
#include "world/level/WorldInfo.h"
#include "world/level/dimension/WorldProvider.h"

namespace RevisionEngine
{

SaveOldDir::SaveOldDir(const std::filesystem::path& file, const std::string& s, bool flag) : SaveHandler(file, s, flag)
{
}

IChunkLoader* SaveOldDir::getChunkLoader(WorldProvider* worldprovider)
{
    // directory, with WorldProviderHell/End writing to DIM-1/DIM1 so each
    // dimension keeps its own region files.
    if (worldprovider != nullptr && worldprovider->worldType == -1)
    {
        std::filesystem::path netherDir = saveDirectory / "DIM-1";
        std::filesystem::create_directories(netherDir);
        return new ThreadedChunkLoader(netherDir);
    }

    if (worldprovider != nullptr && worldprovider->worldType == 1)
    {
        std::filesystem::path endDir = saveDirectory / "DIM1";
        std::filesystem::create_directories(endDir);
        return new ThreadedChunkLoader(endDir);
    }

    return new ThreadedChunkLoader(saveDirectory);
}

void SaveOldDir::saveWorldInfoAndPlayer(WorldInfo* worldinfo, const std::vector<EntityPlayer*>& list)
{
    worldinfo->setSaveVersion(19132);
    SaveHandler::saveWorldInfoAndPlayer(worldinfo, list);
}

} // namespace RevisionEngine

