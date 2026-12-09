#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace RevisionEngine
{

class EntityPlayer;
class IChunkLoader;
class WorldInfo;
class WorldProvider;

// Interface for per-world storage of level data and players.
class ISaveHandler
{
public:
    virtual ~ISaveHandler() = default;

    virtual WorldInfo* loadWorldInfo() = 0;
    virtual void checkSessionLock() = 0;
    virtual IChunkLoader* getChunkLoader(WorldProvider* worldprovider) = 0;
    virtual void saveWorldInfoAndPlayer(WorldInfo* worldinfo, const std::vector<EntityPlayer*>& list) = 0;
    virtual void saveWorldInfo(WorldInfo* worldinfo) = 0;
    virtual std::filesystem::path getMapFile(const std::string& s) = 0;
    virtual std::string getSaveDirectoryName() = 0;
};

} // namespace RevisionEngine
