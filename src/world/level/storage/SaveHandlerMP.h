#pragma once

#include "world/level/storage/ISaveHandler.h"

namespace RevisionEngine
{

class IChunkLoader;
class WorldInfo;
class WorldProvider;

// Save handler for a multiplayer client; nothing is written locally.
class SaveHandlerMP : public ISaveHandler
{
public:
    SaveHandlerMP() = default;

    WorldInfo* loadWorldInfo() override;
    void checkSessionLock() override;
    IChunkLoader* getChunkLoader(WorldProvider* worldprovider) override;
    void saveWorldInfoAndPlayer(WorldInfo* worldinfo, const std::vector<EntityPlayer*>& list) override;
    void saveWorldInfo(WorldInfo* worldinfo) override;
    std::filesystem::path getMapFile(const std::string& s) override;
    std::string getSaveDirectoryName() override;
};

} // namespace RevisionEngine