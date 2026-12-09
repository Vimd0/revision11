#pragma once

#include "world/level/storage/ISaveHandler.h"

#include <string>

namespace RevisionEngine
{

// Save handler for worlds that are not written to disk.
class NoSaveHandler : public ISaveHandler
{
public:
    NoSaveHandler() = default;

    WorldInfo* loadWorldInfo() override;
    void checkSessionLock() override;
    IChunkLoader* getChunkLoader(WorldProvider* worldprovider) override;
    void saveWorldInfoAndPlayer(WorldInfo* worldinfo, const std::vector<EntityPlayer*>& list) override;
    void saveWorldInfo(WorldInfo* worldinfo) override;
    std::filesystem::path getMapFile(const std::string& s) override;
    std::string getSaveDirectoryName() override;
};

} // namespace RevisionEngine
