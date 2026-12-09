#pragma once

#include <string>

namespace RevisionEngine::nbt
{
class NBTTagCompound;
}

namespace RevisionEngine
{

// Cached status of one multiplayer server entry.
class ServerNBTStorage
{
public:
    ServerNBTStorage(const std::string& name, const std::string& host);

    nbt::NBTTagCompound* getCompoundTag() const;
    static ServerNBTStorage* createServerNBTStorage(nbt::NBTTagCompound* nbt);

    std::string name;
    std::string host;
    std::string playerCount;
    std::string motd;
    long long lag;
    bool polled;
};

} // namespace RevisionEngine

