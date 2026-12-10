#pragma once

#include <map>
#include <string>
#include <vector>
#include <cstdint>

namespace RevisionEngine
{

class ISaveHandler;
class WorldSavedData;

// Stores named WorldSavedData entries and their id counters.
class MapStorage
{
public:
    explicit MapStorage(ISaveHandler* isavehandler);

    WorldSavedData* loadData(const char* classTag, const std::string& s);
    void setData(const std::string& s, WorldSavedData* worldsaveddata);
    void saveAllData();
    int getUniqueDataId(const std::string& s);

private:
    void saveData(WorldSavedData* worldsaveddata);
    void loadIdCounts();

    ISaveHandler* saveHandler;
    std::map<std::string, WorldSavedData*> loadedDataMap;
    std::vector<WorldSavedData*> loadedDataList;
    std::map<std::string, std::int16_t> idCounts;
};

} // namespace RevisionEngine
