#pragma once

#include "world/level/storage/ISaveFormat.h"

#include <filesystem>
#include <string>
#include <vector>

namespace RevisionEngine
{

class SaveHandler;

// Save format used by the current region-based worlds.
class SaveFormatOld : public ISaveFormat
{
public:
    SaveFormatOld(const std::filesystem::path& file);

    std::string getFormatName() override;
    std::vector<SaveFormatComparator*> getSaveList() override;
    void flushCache() override;
    WorldInfo* getWorldInfo(const std::string& s) override;
    ISaveHandler* getSaveLoader(const std::string& s, bool flag) override;
    bool isOldMapFormat(const std::string& s) override;
    bool convertMapFormat(const std::string& s, IProgressUpdate* iprogressupdate) override;
    void renameWorld(const std::string& s, const std::string& s1) override;
    void deleteWorldDirectory(const std::string& s) override;

protected:
    std::filesystem::path savesDirectory;

private:
    WorldInfo* readLevelData(const std::filesystem::path& worldDir);
};

} // namespace RevisionEngine
