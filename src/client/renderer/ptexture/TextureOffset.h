#pragma once

namespace RevisionEngine
{

// Horizontal and vertical texture offset of a named model box.
class TextureOffset
{
public:
    const int field_40734_a;
    const int field_40733_b;

    TextureOffset(int i, int j) : field_40734_a(i) , field_40733_b(j)
    {
    }
};

} // namespace RevisionEngine
