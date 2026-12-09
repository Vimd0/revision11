#pragma once

#include "nbt/NBTBase.h"

#include <cstdint>

namespace RevisionEngine::nbt
{

// NBT tag holding a signed short.
class NBTTagShort : public NBTBase
{
public:
    std::int16_t shortValue = 0;

    explicit NBTTagShort(const std::string& key);
    NBTTagShort(const std::string& key, std::int16_t value);

    void writeTagContents(std::ostream& out) const override;
    void readTagContents(std::istream& in) override;
    std::int8_t getType() const override;
    std::string toString() const override;
    bool equals(const NBTBase& other) const override;
    NBTBase* cloneTag() const override;
};

} // namespace RevisionEngine::nbt
