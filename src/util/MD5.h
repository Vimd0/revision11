#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace RevisionEngine::util
{

// MD5 digest helper that mirrors Java MessageDigest output.
class MD5
{
public:
    static std::array<std::uint8_t, 16> digest(const std::string& input);

    static std::string bigIntegerHex(const std::vector<std::uint8_t>& bytes);

    static std::string md5Hex(const std::string& input);
};

} // namespace RevisionEngine::util
