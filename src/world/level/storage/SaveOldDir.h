#pragma once

#include "world/level/storage/SaveHandler.h"

#include <filesystem>
#include <string>
#include <vector>

namespace RevisionEngine
{

// Save handler for the older per-chunk directory layout.
class SaveOldDir : public SaveHandler
{
public:
    SaveOldDir(const std::filesystem::path& file, const std::string& s, bool flag);

    IChunkLoader* getChunkLoader(WorldProvider* worldprovider) override;
    void saveWorldInfoAndPlayer(WorldInfo* worldinfo, const std::vector<EntityPlayer*>& list) override;
};

} // namespace RevisionEngine
