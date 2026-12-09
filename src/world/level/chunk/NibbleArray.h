#pragma once

#include <cstdint>

namespace RevisionEngine
{

// Packed 4-bit array used for block and sky light.
class NibbleArray
{
public:
    std::uint8_t* data;
    const int chunkSizeYShift;
    const int chunkSizeYZShift;

    NibbleArray(int i, int j);
    NibbleArray(std::uint8_t* abyte0, int i);
    ~NibbleArray();

    NibbleArray(const NibbleArray&) = delete;
    NibbleArray& operator=(const NibbleArray&) = delete;

    int getNibble(int i, int j, int k) const;
    void setNibble(int i, int j, int k, int l);
    bool isValid() const;
};

} // namespace RevisionEngine
