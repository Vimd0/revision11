#pragma once

#include "nbt/NBTBase.h"

#include <cstdint>
#include <vector>

namespace RevisionEngine::nbt
{

// NBT tag holding a byte array.
class NBTTagByteArray : public NBTBase
{
public:
    std::vector<std::uint8_t> byteArray;

    explicit NBTTagByteArray(const std::string& key);
    NBTTagByteArray(const std::string& key, std::vector<std::uint8_t> value);

    void writeTagContents(std::ostream& out) const override;
    void readTagContents(std::istream& in) override;
    std::int8_t getType() const override;
    std::string toString() const override;
    bool equals(const NBTBase& other) const override;
    NBTBase* cloneTag() const override;
};

} // namespace RevisionEngine::nbt
