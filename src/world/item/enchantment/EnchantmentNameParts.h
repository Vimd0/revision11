#pragma once

#include "util/Random.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

// Word lists used to build random enchantment names.
class EnchantmentNameParts
{
public:
    static EnchantmentNameParts* field_40253_a;

    EnchantmentNameParts();

    std::string func_40249_a();
    void func_40250_a(long long l);

private:
    util::Random field_40251_b;
    const std::vector<std::string> field_40252_c;
};

} // namespace RevisionEngine
