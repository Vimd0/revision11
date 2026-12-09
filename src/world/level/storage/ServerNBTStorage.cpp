#include "world/level/storage/ServerNBTStorage.h"
#include "nbt/NBTTagCompound.h"

namespace RevisionEngine
{

ServerNBTStorage::ServerNBTStorage(const std::string& name, const std::string& host) : name(name), host(host), playerCount(""), motd(""), lag(0), polled(false)
{
}

nbt::NBTTagCompound* ServerNBTStorage::getCompoundTag() const
{
    nbt::NBTTagCompound* tag = new nbt::NBTTagCompound();
    tag->setString("name", name);
    tag->setString("ip", host);
    return tag;
}

ServerNBTStorage* ServerNBTStorage::createServerNBTStorage(nbt::NBTTagCompound* nbt)
{
    return new ServerNBTStorage(nbt->getString("name"), nbt->getString("ip"));
}

} // namespace RevisionEngine
