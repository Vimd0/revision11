#pragma once

#include "nbt/NBTBase.h"

#include <cstdint>
#include <vector>

namespace RevisionEngine::nbt
{

class NBTTagList : public NBTBase
{
public:
    NBTTagList();
    explicit NBTTagList(const std::string& key);
    ~NBTTagList() override;

    void writeTagContents(std::ostream& out) const override;
    void readTagContents(std::istream& in) override;
    std::int8_t getType() const override;
    std::string toString() const override;
    bool equals(const NBTBase& other) const override;
    NBTBase* cloneTag() const override;

    void setTag(NBTBase* tag);
    NBTBase* tagAt(int index);
    int tagCount() const;
    std::int8_t getTagType() const;

private:
    void clearTags();

    std::vector<NBTBase*> tagList;
    std::int8_t tagType;
};

} // namespace RevisionEngine::nbt
