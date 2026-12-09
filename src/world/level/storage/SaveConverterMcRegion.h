#pragma once

#include "world/level/storage/SaveFormatOld.h"

#include <filesystem>
#include <string>
#include <vector>

namespace RevisionEngine
{

// Converts old McRegion saves to the current format.
class SaveConverterMcRegion : public SaveFormatOld
{
public:
    SaveConverterMcRegion(const std::filesystem::path& file);

    std::string getFormatName() override;
    std::vector<SaveFormatComparator*> getSaveList() override;
    ISaveHandler* getSaveLoader(const std::string& s, bool flag) override;
    bool isOldMapFormat(const std::string& s) override;
    bool convertMapFormat(const std::string& s, IProgressUpdate* iprogressupdate) override;
    void flushCache() override;
};

} // namespace RevisionEngine
