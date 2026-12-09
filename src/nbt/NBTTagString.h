#pragma once

#include "nbt/NBTBase.h"

#include <string>

namespace RevisionEngine::nbt
{

// NBT tag holding a UTF-8 string.
class NBTTagString : public NBTBase
{
public:
    std::string stringValue;

    explicit NBTTagString(const std::string& key);
    NBTTagString(const std::string& key, const char* value);
    NBTTagString(const std::string& key, std::string value);

    void writeTagContents(std::ostream& out) const override;
    void readTagContents(std::istream& in) override;
    std::int8_t getType() const override;
    std::string toString() const override;
    bool equals(const NBTBase& other) const override;
    NBTBase* cloneTag() const override;
};

} // namespace RevisionEngine::nbt
