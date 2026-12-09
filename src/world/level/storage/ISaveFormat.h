#pragma once

#include <string>
#include <vector>

namespace RevisionEngine
{

class IProgressUpdate;
class ISaveHandler;
class SaveFormatComparator;
class WorldInfo;

// Interface for a save format that lists, converts and loads worlds.
class ISaveFormat
{
public:
    virtual ~ISaveFormat() = default;

    virtual std::string getFormatName() = 0;
    virtual std::vector<SaveFormatComparator*> getSaveList() = 0;
    virtual void flushCache() = 0;
    virtual WorldInfo* getWorldInfo(const std::string& s) = 0;
    virtual ISaveHandler* getSaveLoader(const std::string& s, bool flag) = 0;
    virtual bool isOldMapFormat(const std::string& s) = 0;
    virtual bool convertMapFormat(const std::string& s, IProgressUpdate* iprogressupdate) = 0;
    virtual void renameWorld(const std::string& s, const std::string& s1) = 0;
    virtual void deleteWorldDirectory(const std::string& s) = 0;
};

} // namespace RevisionEngine
