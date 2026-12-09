#pragma once

#include <string>

#include "util/MD5.h"

namespace RevisionEngine
{

// Salted MD5 hasher used for player and server identifiers.
class MD5String
{
public:
    std::string field_27370_a;

    explicit MD5String(const std::string& s) : field_27370_a(s)
    {
    }

    std::string func_27369_a(const std::string& s)
    {
        std::string s1 = field_27370_a + s;
        return RevisionEngine::util::MD5::md5Hex(s1);
    }
};

} // namespace RevisionEngine
