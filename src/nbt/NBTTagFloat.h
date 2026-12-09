#pragma once

#include "nbt/NBTBase.h"

namespace RevisionEngine::nbt
{

// NBT tag holding a float.
class NBTTagFloat : public NBTBase
{
public:
    float floatValue = 0.0f;

    explicit NBTTagFloat(const std::string& key);
    NBTTagFloat(const std::string& key, float value);

    void writeTagContents(std::ostream& out) const override;
    void readTagContents(std::istream& in) override;
    std::int8_t getType() const override;
    std::string toString() const override;
    bool equals(const NBTBase& other) const override;
    NBTBase* cloneTag() const override;
};

} // namespace RevisionEngine::nbt
