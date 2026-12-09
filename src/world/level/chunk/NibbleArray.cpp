#include "world/level/chunk/NibbleArray.h"

namespace RevisionEngine
{

NibbleArray::NibbleArray(int i, int j) : data(new std::uint8_t[i >> 1]()), chunkSizeYShift(j), chunkSizeYZShift(j + 4)
{
}

NibbleArray::NibbleArray(std::uint8_t* abyte0, int i) : data(abyte0), chunkSizeYShift(i), chunkSizeYZShift(i + 4)
{
}

NibbleArray::~NibbleArray()
{
    delete[] data;
}

int NibbleArray::getNibble(int i, int j, int k) const
{
    int l = i << chunkSizeYZShift | k << chunkSizeYShift | j;
    int i1 = l >> 1;
    int j1 = l & 1;
    if (j1 == 0)
    {
        return data[i1] & 0xf;
    }
    else
    {
        return data[i1] >> 4 & 0xf;
    }
}

void NibbleArray::setNibble(int i, int j, int k, int l)
{
    int i1 = i << chunkSizeYZShift | k << chunkSizeYShift | j;
    int j1 = i1 >> 1;
    int k1 = i1 & 1;
    if (k1 == 0)
    {
        data[j1] = (std::uint8_t)(data[j1] & 0xf0 | l & 0xf);
    }
    else
    {
        data[j1] = (std::uint8_t)(data[j1] & 0xf | (l & 0xf) << 4);
    }
}

bool NibbleArray::isValid() const
{
    return data != nullptr;
}

} // namespace RevisionEngine
