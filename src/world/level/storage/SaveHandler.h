#pragma once

#include "world/level/storage/ISaveHandler.h"

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace RevisionEngine::nbt
{
    class NBTTagCompound;
}

namespace RevisionEngine
{

// Disk save handler for a single world directory.
class SaveHandler : public ISaveHandler
{
public:
    SaveHandler(const std::filesystem::path& file, const std::string& s, bool flag);

    WorldInfo* loadWorldInfo() override;
    void checkSessionLock() override;
    IChunkLoader* getChunkLoader(WorldProvider* worldprovider) override;
    void saveWorldInfoAndPlayer(WorldInfo* worldinfo, const std::vector<EntityPlayer*>& list) override;
    void saveWorldInfo(WorldInfo* worldinfo) override;
    std::filesystem::path getMapFile(const std::string& s) override;
    std::string getSaveDirectoryName() override;
    std::filesystem::path getPlayersDirectory() const { return playersDirectory; }

protected:
    std::filesystem::path saveDirectory;
    std::filesystem::path playersDirectory;
    std::filesystem::path mapDataDir;

    virtual nbt::NBTTagCompound* readLevelDataTag(const std::filesystem::path& levelDat);

private:
    void createSessionLock();

    std::int64_t now;
    std::string saveDirectoryName;
};

} // namespace RevisionEngine
