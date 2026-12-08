#include "nbt/NBTTagList.h"

#include "nbt/NBTIO.h"

#include <ios>

namespace RevisionEngine::nbt
{

NBTTagList::NBTTagList() : NBTBase(""), tagType(0)
{
}

NBTTagList::NBTTagList(const std::string& key) : NBTBase(key), tagType(0)
{
}

NBTTagList::~NBTTagList()
{
    clearTags();
}

void NBTTagList::clearTags()
{
    for (NBTBase* tag : tagList)
    {
        delete tag;
    }
    tagList.clear();
}

void NBTTagList::writeTagContents(std::ostream& out) const
{
    std::int8_t type = 1;
    if (!tagList.empty())
    {
        type = tagList[0]->getType();
    }
    io::writeByte(out, type);
    io::writeInt(out, static_cast<std::int32_t>(tagList.size()));
    for (const NBTBase* tag : tagList)
    {
        tag->writeTagContents(out);
    }
}

void NBTTagList::readTagContents(std::istream& in)
{
    tagType = io::readByte(in);
    const std::int32_t count = io::readInt(in);
    clearTags();
    // A corrupt or foreign file can claim a negative or enormous list length.
    if (count < 0 || count > 0x100000)
    {
        in.setstate(std::ios::failbit);
        return;
    }
    for (std::int32_t i = 0; i < count; i++)
    {
        NBTBase* tag = NBTBase::createTagOfType(tagType, "");
        if (tag == nullptr)
        {
            // Unknown element type
            in.setstate(std::ios::failbit);
            return;
        }
        tag->readTagContents(in);
        tagList.push_back(tag);
    }
}

std::int8_t NBTTagList::getType() const
{
    return 9;
}

std::string NBTTagList::toString() const
{
    return std::to_string(tagList.size()) + " entries of type " + NBTBase::getTagName(tagType);
}

bool NBTTagList::equals(const NBTBase& other) const
{
    if (!NBTBase::equals(other))
    {
        return false;
    }
    const NBTTagList& list = static_cast<const NBTTagList&>(other);
    if (tagType != list.tagType)
    {
        return false;
    }
    if (tagList.size() != list.tagList.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < tagList.size(); i++)
    {
        if (!tagList[i]->equals(*list.tagList[i]))
        {
            return false;
        }
    }
    return true;
}

NBTBase* NBTTagList::cloneTag() const
{
    NBTTagList* list = new NBTTagList(getKey());
    list->tagType = tagType;
    for (const NBTBase* tag : tagList)
    {
        list->tagList.push_back(tag->cloneTag());
    }
    return list;
}

void NBTTagList::setTag(NBTBase* tag)
{
    tagType = tag->getType();
    tagList.push_back(tag);
}

NBTBase* NBTTagList::tagAt(int index)
{
    return tagList.at(static_cast<std::size_t>(index));
}

int NBTTagList::tagCount() const
{
    return static_cast<int>(tagList.size());
}

std::int8_t NBTTagList::getTagType() const
{
    return tagType;
}

} // namespace RevisionEngine::nbt
